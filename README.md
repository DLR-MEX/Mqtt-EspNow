# Mqtt+Espnow

Gateway ESP-NOW para comunicación con Ubidots usando MQTT.


## Descripción

Este proyecto implementa una comunicación inalámbrica entre dos módulos ESP32 utilizando el protocolo ESP-NOW. Un dispositivo actúa como **maestro** y el otro como **esclavo**.

- El **Maestro** se conecta a una red WiFi para obtener el canal de comunicación y, posteriormente, se comunica con el esclavo a través de ESP-NOW. Además, se conecta a un broker MQTT (Ubidots) para enviar los datos recibidos del esclavo.
- El **Esclavo** recibe comandos del maestro, lee un valor de sensor (en este caso, simulado) y lo envía de vuelta al maestro.

## Características

- **Comunicación ESP-NOW:** Rápida y eficiente comunicación entre dispositivos ESP32 sin necesidad de un router WiFi (una vez que se conoce el canal).
- **Gateway MQTT:** El maestro actúa como un gateway, publicando los datos del sensor en Ubidots a través de MQTT.
- **Watchdog:** El esclavo implementa un watchdog que reinicia la conexión si no recibe mensajes del maestro en un tiempo determinado, o si falla el envío de una respuesta.
- **Reconexión Automática:** Tanto el maestro como el esclavo tienen mecanismos para reintentar la conexión en caso de fallo.
- **Estructura Modular:** El código está organizado en archivos de cabecera (`.hpp`) para facilitar la lectura y el mantenimiento.

## Estructura del Proyecto

```
.
├── Esclavo_EspNow
│   └── Esclavo_EspNow.ino
└── UbidotsMqtt_Maestro_EspNow
    ├── Config.h
    ├── Esp32Info.hpp
    ├── MqttService.hpp
    ├── MqttUtils.hpp
    ├── QueueCommands.hpp
    ├── SerialPrintf.hpp
    └── UbidotsMqtt_Maestro_EspNow.ino
```

### Esclavo_EspNow

- `Esclavo_EspNow.ino`: Contiene la lógica del dispositivo esclavo. Inicializa ESP-NOW, espera comandos del maestro, simula la lectura de un sensor y envía la respuesta.

### UbidotsMqtt_Maestro_EspNow

- `UbidotsMqtt_Maestro_EspNow.ino`: El corazón del dispositivo maestro. Gestiona la conexión WiFi, MQTT y la comunicación ESP-NOW con el esclavo.
- `Config.h`: Archivo de configuración para las credenciales de WiFi, la dirección MAC del esclavo y las claves de Ubidots.
- `MqttService.hpp`: Contiene todas las funciones relacionadas con la publicación y suscripción a tópicos MQTT.
- `MqttUtils.hpp`: Utilidades para la gestión de la conexión WiFi y MQTT (reconectar, eventos, etc.).
- `Esp32Info.hpp`: Funciones para obtener información del ESP32, como la razón del último reinicio o la memoria libre.
- `QueueCommands.hpp`: Un sistema de cola para gestionar comandos.
- `SerialPrintf.hpp`: Funciones para imprimir mensajes de depuración o para el plotter serie.

## Cómo Empezar

### Prerrequisitos

- **Hardware:**
  - 2 x ESP32
- **Software:**
  - [Arduino IDE](https://www.arduino.cc/en/software)
  - Placas ESP32 instaladas en el Arduino IDE.
  - Librerías:
    - [`AsyncTCP`](https://github.com/ESP32Async/AsyncTCP)  
      versión recomendada `3.4.8`, necesaria para la libreria MQTT asíncrona.
    - [`AsyncMqttClient`](https://github.com/marvinroger/async-mqtt-client/tree/develop)  
      Versión recomendada: `3.1.1`, para conexión MQTT asíncrona.
    - [`ArduinoJson.h`](https://arduinojson.org/?utm_source=meta&utm_medium=library.properties)  
      Versión recomendada: `7.4.1`, para estructurar payload en json.

### Configuración

1. **Esclavo:**
   - No requiere configuración previa, pero necesitarás obtener su dirección MAC. Carga el código del esclavo y abre el monitor serie para ver la MAC.

2. **Maestro:**
   - Abre `UbidotsMqtt_Maestro_EspNow/Config.h`.
   - Modifica las credenciales de tu red WiFi:
     ```cpp
     const char* ssid = "TU_SSID";
     const char* password = "TU_PASSWORD";
     ```
   - Actualiza la dirección MAC del esclavo con la que obtuviste en el paso anterior:
     ```cpp
     uint8_t slaveMacAddress[] = {0x48, 0xE7, 0x29, 0x9E, 0x58, 0x38}; // Reemplaza con la MAC de tu esclavo
     ```
   - Configura tus credenciales de Ubidots:
     ```cpp
     const char* Key = "TU_API_KEY_DE_UBIDOTS";
     const char* EndPoint = "/v1.6/devices/tu-device-label";
     ```

### Compilación y Carga

1. Conecta cada ESP32 a tu ordenador.
2. Abre el Arduino IDE y selecciona el puerto COM correcto para cada uno.
3. Carga `Esclavo_EspNow.ino` en un ESP32.
4. Carga `UbidotsMqtt_Maestro_EspNow.ino` en el otro ESP32.
5. Abre el monitor serie para ambos dispositivos para ver los mensajes de depuración.

## Funcionamiento

- Al arrancar, el **maestro** se conecta a la red WiFi.
- Una vez conectado a WiFi, obtiene el canal del router y lo usa para inicializar ESP-NOW.
- El **maestro** añade al **esclavo** como un "peer" y comienza a enviarle un comando cada 5 segundos.
- El **esclavo**, al recibir el comando, "lee" un sensor y envía los datos de vuelta.
- El **maestro** recibe la respuesta y la publica en Ubidots a través de MQTT.
- Si el **esclavo** deja de recibir mensajes durante 20 segundos, reiniciará su conexión ESP-NOW para intentar solucionar problemas.
