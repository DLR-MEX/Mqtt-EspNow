#pragma once

// Declaración anticipada para que WiFiEvent pueda encontrar InitEspNow.
void InitEspNow();

TimerHandle_t mqttReconnectTimer;
TimerHandle_t wifiReconnectTimer;

void ConnectWiFi_STA(bool useStaticIP = false) {

  debugPrintf("\n");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  // if(useStaticIP) WiFi.config(ip, gateway, subnet);


  unsigned long startAttemptTime = millis();
  const unsigned long timeout = 20000;  // 10 segundos

  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < timeout) {
    delay(100);
    //Serial.print('.');
    debugPrintf(".");
  }

  if (WiFi.status() != WL_CONNECTED) {
    //snprintf(message,sizeof(message), "\n❌ No se pudo conectar. Reiniciando conexion... Intento: %d", wifiReconnectAttempts);
    //Serial.println(message);
    debugPrintf("\n❌ No se pudo conectar. Reiniciando conexion... Intento: %d\n",wifiReconnectAttempts);
    if (wifiReconnectAttempts > 5) {
      //Serial.println("Fallo crítico. Reiniciando...");
      debugPrintf("Fallo crítico. Reiniciando...\n");
      delay(100);
      ESP.restart();
    }
  } else {
    wifiReconnectAttempts = 1;  // Se restablece si logra reconectar
  }
   wifiReconnectAttempts++;
}

void ConnectWiFi_AP(bool useStaticIP = false) {
  Serial.println("");
  WiFi.mode(WIFI_AP);
  while (!WiFi.softAP(ssid, password)) {
    Serial.println(".");
    delay(100);
  }
  // if(useStaticIP) WiFi.softAPConfig(ip, gateway, subnet);

  Serial.println("");
  Serial.print("Iniciado AP:\t");
  Serial.println(ssid);
  Serial.print("IP address:\t");
  Serial.println(WiFi.softAPIP());
}

void ConnectToMqtt() {
  //Serial.print("Connecting to MQTT...Intento ");
  //Serial.println(mqttReconnectAttempts);
  debugPrintf("Connecting to MQTT...Intento %d\n",mqttReconnectAttempts);
  mqttClient.connect();
}

void WiFiEvent(WiFiEvent_t event) {
  debugPrintf("[WiFi-event] event: %d\n",event);
  switch (event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      debugPrintf("WiFi conectado! %s\n", WiFi.localIP().toString().c_str());
      
      // Ahora que el WiFi está conectado y tenemos un canal, inicializamos ESP-NOW.
      InitEspNow();

      // Después, conectamos a MQTT.
      ConnectToMqtt();
      xTimerStop(wifiReconnectTimer, 0);
      break;

    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      debugPrintf("WiFi lost connection\n");
      //Serial.println("WiFi lost connection");
      WiFi.disconnect(true);
      xTimerStop(mqttReconnectTimer, 0);  // ensure we don't reconnect to MQTT while reconnecting to Wi-Fi
      xTimerStart(wifiReconnectTimer, 0);
      break;

    default:
      break;
  }
}

void OnMqttConnect(bool sessionPresent) {
  debugPrintf("Connected to MQTT.\n");
  debugPrintf("Session present: %d\n", sessionPresent);
  
  //Serial.println("Connected to MQTT.");
  //Serial.print("Session present: ",);
  //Serial.println(sessionPresent);
  mqttReconnectAttempts = 1; 
  //SuscribeMqtt(EndPointVibrationConfig);
  connectedAt = millis();  // marcar tiempo de conexión
  ResubscribeMqtt();
}

void OnMqttDisconnect(AsyncMqttClientDisconnectReason reason) {
  debugPrintf("Disconnected from MQTT.\n");
  //Serial.println("Disconnected from MQTT.");
  mqttReconnectAttempts++;
   if (mqttReconnectAttempts > 10) 
   {
      debugPrintf("Fallo crítico. Reiniciando...\n");
      //Serial.println("Fallo crítico. Reiniciando...");
      delay(100);
      ESP.restart();
    }
 
  if (WiFi.isConnected()) {
    xTimerStart(mqttReconnectTimer, 0);
  }
}

void OnMqttSubscribe(uint16_t packetId, uint8_t qos) {
  //debugPrintf("Subscribe acknowledged.\n  packetId: %d\n   qos: %d\n",packetId,qos);

  Serial.println("Subscribe acknowledged.");
  Serial.print("  packetId: ");
  Serial.println(packetId);
  Serial.print("  qos: ");
  Serial.println(qos);
}

void OnMqttUnsubscribe(uint16_t packetId) {
  //debugPrintf("Unsubscribe acknowledged.\n  packetId: %d\n",packetId);
  //mqttClient.disconnect();
  Serial.println("Unsubscribe acknowledged.");
  Serial.print("  packetId: ");
  Serial.println(packetId);
}

void OnMqttPublish(uint16_t packetId) {
  //debugPrintf("Publish acknowledged.\n  packetId: %d\n",packetId);
  //Serial.println("Publish acknowledged.");
  //Serial.print("  packetId: ");
  //Serial.println(packetId);
}

void InitMqtt() {
  mqttReconnectTimer = xTimerCreate("mqttTimer", pdMS_TO_TICKS(2000), pdFALSE, (void*)0, reinterpret_cast<TimerCallbackFunction_t>(ConnectToMqtt));
  wifiReconnectTimer = xTimerCreate("wifiTimer", pdMS_TO_TICKS(5000), pdFALSE, (void*)0, reinterpret_cast<TimerCallbackFunction_t>(ConnectWiFi_STA));
  mqttClient.setCleanSession(true); 
  mqttClient.onConnect(OnMqttConnect);
  mqttClient.onDisconnect(OnMqttDisconnect);

  mqttClient.onSubscribe(OnMqttSubscribe);
  mqttClient.onUnsubscribe(OnMqttUnsubscribe);

  mqttClient.onMessage(OnMqttReceived);
  mqttClient.onPublish(OnMqttPublish);

  //mqttClient.setCredentials("Daniel","1234");
  mqttClient.setCredentials(Key, "");
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
}


