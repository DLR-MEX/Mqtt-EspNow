#include <esp_now.h>
#include <WiFi.h>
#include "esp_wifi.h"  // Necesaria para obtener el canal WiFi

// --- ESTRUCTURAS DE MENSAJES ---
typedef struct struct_command_message {
  int command;
} struct_command_message;

typedef struct struct_response_message {
  float sensor_value;
  char status[32];
} struct_response_message;

struct_command_message commandReceived;
struct_response_message responseToSend;

// --- VARIABLES GLOBALES PARA WATCHDOG ---
volatile unsigned long lastRecvTime = 0;
volatile bool send_failure = false;
const int REINIT_TIMEOUT_MS = 20000;

// --- DECLARACIÓN ANTICIPADA ---
void initEspNow(bool is_reinitialization);
void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len);


// --- FUNCIÓN DE INICIALIZACIÓN (WIFI Y ESP-NOW) ---
void initEspNow(bool is_reinitialization) {
  Serial.print("\n--- ");
  if (is_reinitialization) {
    Serial.print("Reiniciando");
  } else {
    Serial.print("Iniciando");
  }
  Serial.println(" WiFi y ESP-NOW ---");
  
  if (is_reinitialization) {
    // Solo de-inicializar si es un reinicio, no en el arranque inicial.
    // Esto previene un crash si se llama deinit antes de que init haya corrido.
    esp_now_deinit();
    WiFi.disconnect();
  }

  const char *SSID = "INFINITUMA3AF";
  const char *PASSWORD = "RxyKvVD2zN";

  WiFi.mode(WIFI_STA);

  // Conectar a WiFi solo para obtener el canal del router
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Conectando a WiFi para obtener el canal...");
  unsigned long connect_start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
    if (millis() - connect_start > 15000) { // Timeout de 15s para la conexión WiFi
        Serial.println("\nError: No se pudo conectar a WiFi para obtener el canal.");
        return;
    }
  }
  Serial.println("\n✅ WiFi conectado temporalmente.");

  // Obtener canal del router
  uint8_t primaryChan;
  wifi_second_chan_t secondChan;
  esp_wifi_get_channel(&primaryChan, &secondChan);
  Serial.printf("📡 Canal obtenido: %d\n", primaryChan);

  // Desconectar de WiFi, ya no es necesario para la operación normal
  WiFi.disconnect();
  Serial.println("Desconectado de WiFi.");

  // Configurar el canal para ESP-NOW
  if (esp_wifi_set_channel(primaryChan, WIFI_SECOND_CHAN_NONE) != ESP_OK) {
    Serial.println("❌ Error al configurar el canal para ESP-NOW.");
    return;
  }
  Serial.println("✅ Canal de ESP-NOW configurado.");

  // Inicializar ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error inicializando ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("✅ ESP-NOW iniciado. Esperando comandos...");

  // Resetear el temporizador y flag de error
  lastRecvTime = millis();
  send_failure = false;
}


// --- CALLBACK AL RECIBIR DATOS ---
void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  lastRecvTime = millis();

  if (!esp_now_is_peer_exist(info->src_addr)) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, info->src_addr, 6);
    
    esp_err_t addStatus = esp_now_add_peer(&peerInfo);
    if (addStatus != ESP_OK) {
      Serial.println("Error al añadir el peer para la respuesta.");
      return;
    }
  }

  memcpy(&commandReceived, incomingData, sizeof(commandReceived));
  Serial.printf("Comando recibido del maestro: %d\n", commandReceived.command);

  if (commandReceived.command == 1) {
    responseToSend.sensor_value = 25.5 + (random(0, 100) / 100.0);
    strcpy(responseToSend.status, "OK");
  } else {
    responseToSend.sensor_value = 0.0;
    strcpy(responseToSend.status, "Comando desconocido");
  }

  esp_err_t result = esp_now_send(info->src_addr, (uint8_t *)&responseToSend, sizeof(responseToSend));

  if (result == ESP_OK) {
    Serial.println("Respuesta enviada con éxito.");
  } else {
    Serial.println("Error al enviar la respuesta. Se reiniciará la conexión.");
    send_failure = true;
  }
}


// --- SETUP ---
void setup() {
  Serial.begin(115200);
  Serial.println();
  initEspNow(false); // Llamada inicial, no es un reinicio
}


// --- LOOP ---
void loop() {
  if (send_failure || (millis() - lastRecvTime > REINIT_TIMEOUT_MS)) {
    if(send_failure){
      Serial.println("Reinicialización por fallo de envío.");
    } else {
      Serial.println("Reinicialización por timeout (20s sin recibir mensajes).");
    }
    initEspNow(true); // Es un reinicio
  }
  delay(1000);
}