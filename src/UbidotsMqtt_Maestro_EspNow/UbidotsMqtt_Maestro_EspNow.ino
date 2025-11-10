#include <WiFi.h>
#include <AsyncMqttClient.h>
#include <ArduinoJson.h>
#include <esp_now.h>
#include "esp_wifi.h"
#include "config.h"
#include "SerialPrintf.hpp"
#include "QueueCommands.hpp"
#include "Esp32Info.hpp"
#include "MqttService.hpp"
#include "MqttUtils.hpp"

// Estructuras y variables globales (sin cambios)
typedef struct struct_command_message {
  int command;
} struct_command_message;

typedef struct struct_response_message {
  float sensor_value;
  char status[32];
} struct_response_message;

struct_command_message commandToSend;
struct_response_message responseReceived;
esp_now_peer_info_t peerInfo;
bool espNowInitialized = false;

// Funciones de Callback (sin cambios)
void OnDataRecv(const esp_now_recv_info * info, const uint8_t *incomingData, int len) {
  memcpy(&responseReceived, incomingData, sizeof(responseReceived));
  debugPrintf("Respuesta recibida del esclavo: Valor=%.2f, Estado=%s\n", responseReceived.sensor_value, responseReceived.status);
  if (mqttClient.connected()) {
    PublishMqtt(EndPoint, "sensor_esclavo", responseReceived.sensor_value, String(responseReceived.status));
  } else {
    debugPrintf("MQTT no conectado. No se puede publicar la respuesta del esclavo.\n");
  }
}

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  debugPrintf("Estado del último envío ESP-NOW: %s\n", status == ESP_NOW_SEND_SUCCESS ? "Éxito" : "Fallo");
}

void InitEspNow() {
  // PASO 1: Obtener el canal en el que el router nos ha puesto.
  int32_t channel = WiFi.channel();
  debugPrintf("El router está operando en el canal: %d\n", channel);
  
  // PASO 2: Asegurarse de que el esclavo esté en ESTE MISMO CANAL.
  // (Esto se hace en el código del esclavo).

  // PASO 3: Inicializar ESP-NOW.
  // Ya no necesitamos desconectar ni forzar el canal, porque vamos a usar
  // el canal que la conexión Wi-Fi ya estableció.
  if (esp_now_init() != ESP_OK) {
    debugPrintf("Error CRÍTICO al inicializar ESP-NOW\n");
    espNowInitialized = false;
    return;
  }
  
  espNowInitialized = true;
  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  // PASO 4: Configurar el peer, asegurándose de que su canal coincida.
  memcpy(peerInfo.peer_addr, slaveMacAddress, 6);
  peerInfo.channel = channel; // <-- ¡CLAVE! Usamos el canal del router.
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    debugPrintf("Fallo al añadir el peer esclavo\n");
    espNowInitialized = false;
    return;
  }
  
  debugPrintf("===> ESP-NOW inicializado y listo para comunicar en el canal %d. <===\n", channel);
}


void setup(void) {
  Serial.begin(115200);
  delay(500);

  // 2. AHORA, procedemos a conectar a la red Wi-Fi y a MQTT.
  WiFi.onEvent(WiFiEvent);
  InitMqtt();
  ConnectWiFi_STA();
}
// ======================== FIN DE LA CORRECCIÓN DE LÓGICA =========================


void loop() {
  if (WiFi.status() == WL_CONNECTED) {
      if (millis() - lastEspNowSendTime > espNowSendInterval) {
        lastEspNowSendTime = millis();
        
        if (espNowInitialized) {
          commandToSend.command = 1;
          esp_err_t result = esp_now_send(slaveMacAddress, (uint8_t *) &commandToSend, sizeof(commandToSend));
          
          if (result != ESP_OK) {
              debugPrintf("Error al enviar el comando. Código de error: %s\n", esp_err_to_name(result));
          } else {
              debugPrintf("Comando enviado al esclavo...\n");
          }
        } else {
          debugPrintf("No se puede enviar comando: ESP-NOW no está inicializado.\n");
        }
      }
      manageLoopbackTest();
  }
}