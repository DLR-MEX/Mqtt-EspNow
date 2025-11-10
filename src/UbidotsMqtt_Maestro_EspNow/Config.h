#define DEBUG 1  // Cambiar a 0 para ocultar mensajes y activar plotter
//const char* ssid     = "Services";
//const char* password = "SerIC&2x25!";

//const char* ssid = "Totalplay-15A7";
//const char* password = "SPACE2022!";

const char* ssid     = "INFINITUMA3AF";
const char* password = "RxyKvVD2zN";

//const char* ssid     = "DESKTOP-HT233UA 9764";
//const char* password = "123456789";

//const char* ssid     = "Totalplay-B9A4";
//const char* password = "B9A40ED4qYYH7ZSH";

//const char* ssid     = "RUT901_CB3E";
//const char* password = "Space2025!";


// ========================= NUEVA SECCIÓN ESP-NOW ============================
// REEMPLAZA ESTO con la dirección MAC de tu ESP32 esclavo
uint8_t slaveMacAddress[] = {0x48, 0xE7, 0x29, 0x9E, 0x58, 0x38};



//===========================SECCION MQTT SERVICE.HPP ========================================================

const char* Key = "BBUS-9BphsZAZGgWS3pXd7kmsVjMNQbNeGw";
const char* EndPoint = "/v1.6/devices/test-vibracion";


char jsonPayload[4096];

//=========================================SECCION MODBUS SERVICE.HPP ========================================

//IPAddress ip(192, 168, 1, 215);
//IPAddress gateway(192, 168, 1, 254);
//IPAddress subnet(255, 255, 255, 0);



const int32_t espNowSendInterval = 5000;   // Envío de comando ESP-NOW cada 5 segundos
const int32_t serialPrintInterval = 3000;  // Envio a Ubidots
uint32_t lastEspNowSendTime, lastSerialPrintTime;
uint16_t trans;
bool isConnected = false;


uint16_t lowWordToDisplay = 16;
uint16_t highWordToDisplay = 10;

//Mensajes Globales
///char message[64];

//==============================SEGURIDADES INTENTOS DE RECONEXION================================
volatile int wifiReconnectAttempts = 1;
volatile int mqttReconnectAttempts = 1;
//volatile int modbusReconnectAttempts = 1;


unsigned long lastLoopbackPublish = 0;
unsigned long lastLoopbackReceive = 0;
#define LOOPBACK_PUBLISH_INTERVAL 60000 // 5 minutos en milisegundos
#define LOOPBACK_TIMEOUT  70000




//======================SECCION SERIAL PRINTF.HPP=================
char buffer[5024];  // Debug Print
int startIndex = 0;
int endIndex = 43;
//========================PINES ESP32============================
#define GREEN_LED 25   
#define RED_LED 26  
#define BUZZER 33 

unsigned long previousMillisAlarm = 0; 
unsigned long previousMillis = 0; 


bool ledState = LOW; 

TaskHandle_t Task;

//====================COMANDOS ============================

#define MAX_COMMANDS 5

struct ModbusCommand {
    uint16_t reg;
    uint16_t value;
};

ModbusCommand commandQueue[MAX_COMMANDS];
volatile int queueHead = 0;  // índice para agregar comandos
volatile int queueTail = 0;  // índice para procesar comandos