const char* getRestartReason() {
  esp_reset_reason_t reason = esp_reset_reason();
  switch (reason) {
    case ESP_RST_POWERON: return "Encendido";
    case ESP_RST_EXT: return "Reinicio externo (pin RESET)";
    case ESP_RST_SW: return "Reinicio por software";
    case ESP_RST_PANIC: return "Fallo del sistema (panic)";
    case ESP_RST_WDT: return "Watchdog";
    case ESP_RST_BROWNOUT: return "Brownout (baja tensión)";
    default: return "causa desconocida";
  }
}

void MonitoringFreeHeap() {

  debugPrintf("🔍 Heap libre: %d bytes\n", ESP.getFreeHeap());
  debugPrintf("✅ WiFi OK - RSSI: %d dBm\n", WiFi.RSSI());


  if (ESP.getMinFreeHeap() < 15000)  //Monitoreo de memoria RAM en caso de saturar.
  {
    ESP.restart();  // reinicio preventivo
  }

   debugPrintf("Tareas activas: %u\n", uxTaskGetNumberOfTasks());

}