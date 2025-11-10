#pragma once

const char* MQTT_HOST = "industrial.api.ubidots.com";
const int MQTT_PORT = 1883;
AsyncMqttClient mqttClient;


bool isConnectedSlave = false;
unsigned long connectedAt = 0;




String GetPayloadContent(char* data, size_t len) {
  String content = "";
  for (size_t i = 0; i < len; i++) {
    content.concat(data[i]);
  }
  return content;
}


void SuscribeMqtt(const char* endPoint, char* name) {

  String topic = String(endPoint) + "/" + String(name) + "/lv";
  uint16_t packetIdSub = mqttClient.subscribe(topic.c_str(), 0);  // .c_str() convierte String a const char*
  Serial.print("Subscribing at QoS 2, packetId: ");
  Serial.println(packetIdSub);
}


/**
 * @brief Se suscribe a una lista predefinida de tópicos MQTT.
 * @param endPoint La base del tópico MQTT (ej: /v1.6/devices/prueba_lora).
 */
void subscribeToMqttTopics(const char* endPoint) {
  // Define aquí los números de los dispositivos a los que te quieres suscribir.
  // Si necesitas añadir el 4, simplemente agrégalo al array: {1, 4, 7, 8}
  int topicsToSubscribe[] = { 1, 7, 8, 9, 10 };

  const int QOS_LEVEL = 0;  // Define la calidad del servicio en un solo lugar.

  //Serial.println("Iniciando suscripción a tópicos MQTT...");

  // Itera únicamente sobre la lista de tópicos que nos interesan.
  for (int deviceId : topicsToSubscribe) {
    // Buffer para construir el tópico de forma segura y eficiente.
    char topicBuffer[128];

    // Construye el tópico usando snprintf, que es más seguro y eficiente con memoria que la clase String.
    snprintf(topicBuffer, sizeof(topicBuffer), "%s/rg_vbiq_w%d/lv", endPoint, deviceId);

    // Realiza la suscripción
    uint16_t packetIdSub = mqttClient.subscribe(topicBuffer, QOS_LEVEL);

    // Imprime un mensaje de confirmación claro.
    //Serial.printf("Suscrito a: %s (QoS %d) -> PacketID: %u\n", topicBuffer, QOS_LEVEL, packetIdSub);
    //delay(20);
  }
}



void ResubscribeMqtt() {
  if (!mqttClient.connected()) return;

  subscribeToMqttTopics(EndPoint);
  SuscribeMqtt(EndPoint, "ping");
}



// ====== NUEVA FUNCIÓN SOBRECARGADA PARA PUBLICAR RESPUESTA DEL ESCLAVO ======
void PublishMqtt(const char* EndPoint, String key, float value, String context) {
  StaticJsonDocument<512> payload;

  JsonObject nested = payload.createNestedObject(key);
  nested["value"] = value;
  
  // Añade el contexto (estado) si no está vacío
  if (context.length() > 0) {
    JsonObject ctx = nested.createNestedObject("context");
    ctx["status"] = context;
  }

  serializeJson(payload, jsonPayload);

  debugPrintf("Publish (from slave): %s\n", jsonPayload);
  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}


void PublishMqtt(const char* EndPoint, String key, int16_t value, String context = "") {
  StaticJsonDocument<512> payload;

  JsonObject nested = payload.createNestedObject(key);
  nested["value"] = value;  // simula el valor del sensor
  //nested["context"]["status"] = context;

  serializeJson(payload, jsonPayload);

  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}

void PublishMqtt(const char* EndPoint, bool value[], int numberOfRegisters, int numReg) {
  StaticJsonDocument<512> payload;

  for (int i = 1; i <= numberOfRegisters; i++) {
    //String key = "Rg_" + String(i);
    char key[16];
    sprintf(key, "Rg_%d.%d", numReg, i - 1);
    JsonObject temp = payload.createNestedObject(key);
    temp["value"] = (int)value[i - 1];  // simula el valor del sensor
                                        //temp["context"]["status"] = "------";
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);

  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}

void PublishMqtt(const char* EndPoint, uint16_t value[], int numberOfRecords) {
  StaticJsonDocument<512> payload;

  for (int i = 1; i <= numberOfRecords; i++) {
    //String key = "Rg_" + String(i);
    if (i <= 4) {
      char key[8];
      sprintf(key, "Rg_%d", i);
      JsonObject temp = payload.createNestedObject(key);
      temp["value"] = value[i - 1];  // simula el valor del sensor
      //temp["context"]["status"] = "------";
    }
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);

  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}
void PublishMqtt(const char* EndPoint, uint16_t value[], int numberOfRegisters, String nameReg) {
  StaticJsonDocument<512> payload;

  for (int i = 1; i <= numberOfRegisters; i++) {
    //String key = "Rg_" + String(i);
    char key[16];
    sprintf(key, "Rg_%s_r%d", nameReg, i);
    JsonObject temp = payload.createNestedObject(key);
    temp["value"] = (int)value[i - 1];  // simula el valor del sensor
                                        //temp["context"]["status"] = "------";
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);

  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}

void PublishMqtt(const char* EndPoint, float value[], int numberOfRegisters, String nameReg) {
  StaticJsonDocument<2024> payload;

  for (int i = 1; i <= numberOfRegisters; i++) {
    //String key = "Rg_" + String(i);
    char key[16];
    sprintf(key, "Rg_%s_r%d", nameReg, i);
    char bufferRg[17];
    sprintf(bufferRg, "%.4f", value[i - 1]);
    JsonObject temp = payload.createNestedObject(key);
    temp["value"] = bufferRg;  // simula el valor del sensor
                               //temp["context"]["status"] = "------";
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);

  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}


void PublishMqtt(const char* EndPoint, float value[], int numberOfRecords, int initialization) {
  StaticJsonDocument<2024> payload;
  for (int i = initialization; i <= numberOfRecords; i++) {
    //String key = "Rg_" + String(i);
    char key[20];
    sprintf(key, "Rg_%d", i);
    char bufferRg[16];
    sprintf(bufferRg, "%.4f", value[i - 1]);
    JsonObject temp = payload.createNestedObject(key);
    temp["value"] = bufferRg;  // simula el valor del sensor
                               //temp["context"]["status"] = "------";
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);
  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}



void PublisAlerthMqtt(const char* EndPoint, uint16_t value[], int numberOfRecords) {
  StaticJsonDocument<512> payload;

  for (int i = 1; i <= numberOfRecords; i++) {
    //String key = "Rg_" + String(i);
    if (i <= 4) {
      char key[12];
      sprintf(key, "Rg_vbiq_%d", 37 + i);
      JsonObject temp = payload.createNestedObject(key);
      temp["value"] = value[i - 1];  // simula el valor del sensor
    }
  }

  //String jsonPayload;
  serializeJson(payload, jsonPayload);

  //Serial.print("Publish: ");
  //Serial.println(jsonPayload);
  debugPrintf("Publish: %s\n", jsonPayload);

  mqttClient.publish(EndPoint, 1, true, jsonPayload);
}



void OnMqttReceived(char* topic, char* payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total) {

  if (millis() - connectedAt < 5000) {  // ignorar primeros 2 segundos
    return;
  }

  String content = GetPayloadContent(payload, len);
  //Serial.println(content);

  String topicStr = String(topic);
  int lastSlash = topicStr.lastIndexOf('/');                       // último "/"
  int secondLastSlash = topicStr.lastIndexOf('/', lastSlash - 1);  // penúltimo "/"

  String deviceId = topicStr.substring(secondLastSlash + 1, lastSlash);

  Serial.print(deviceId);
  Serial.print(": ");
  Serial.println(content);


  // Reglas para diferentes deviceId / valores
  if (deviceId == "rg_vbiq_w1") {
    if (content == "1.0") {
      enqueueCommand(6000, 1);
    }
  } else if (deviceId == "rg_vbiq_w7") {
    int value = (int)content.toFloat();
    enqueueCommand(6006, value);
  } else if (deviceId == "rg_vbiq_w8") {
    uint16_t val = content.toInt();  // ejemplo de valor variable
    enqueueCommand(6007, val);
  } else if (deviceId == "rg_vbiq_w9") {
    uint16_t val = content.toInt();  // ejemplo de valor variable
    enqueueCommand(6008, val);
  } else if (deviceId == "rg_vbiq_w10") {
    uint16_t val = content.toInt();  // ejemplo de valor variable
    enqueueCommand(6009, val);
  }else if("ping"){
    Serial.println("Sigo vivo");
    lastLoopbackReceive = millis(); // ¡Recibimos nuestro propio mensaje!
  }



  /*
  int lastSlash = topicStr.lastIndexOf('/');
  String variable = topicStr.substring(lastSlash + 1);

  if (variable != "lv") {
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, content);

    if (error) {
      Serial.print("Received on ");
      Serial.print(topic);
      Serial.println(": Error al parsear JSON");
      return;
    }

    // Leer contenido
    Serial.print("Received on ");
    Serial.print(topic);
    Serial.print(": ");
    Serial.print("Temperaturas recibidas:");


    int value = doc["value"];
    const char* status = doc["context"]["status"];
    Serial.printf("valor: %d, estado: %s\n", value, status);
  }*/
}


void manageLoopbackTest() {
  // --- 1. Publicar el Ping ---
  if (millis() - lastLoopbackPublish > LOOPBACK_PUBLISH_INTERVAL) {
    lastLoopbackPublish = millis(); // Reinicia el timer de publicación
    // Publica un mensaje simple para probar la conexión
    PublishMqtt(EndPoint, "ping", 1);
    Serial.println("Ping de loopback enviado.");
  }

  // --- 2. Verificar el Timeout (Watchdog) ---
  if (mqttClient.connected() && (millis() - lastLoopbackReceive > LOOPBACK_TIMEOUT)) {
    Serial.println("!!! LOOPBACK TIMEOUT: No se recibió respuesta. Forzando re-suscripción...");
    
    // Resetea el timer para evitar bucles de acción
    connectedAt = millis();  // Tiempo Ignorar primeros mensajes recibidos de la suscripción.
    lastLoopbackReceive = millis();  // Reiniciar timer watchDog.
    
    // <<<<<<<<<<<<<<< CAMBIO CLAVE AQUÍ <<<<<<<<<<<<<<<
    // En lugar de reconectar, solo nos volvemos a suscribir.
    ResubscribeMqtt();
  }
}