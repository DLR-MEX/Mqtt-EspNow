
// Para proteger el acceso a la cola (sección crítica)
portMUX_TYPE queueMux = portMUX_INITIALIZER_UNLOCKED;

bool enqueueCommand(uint16_t reg, uint16_t value) {
    portENTER_CRITICAL(&queueMux);
    int nextHead = (queueHead + 1) % MAX_COMMANDS;
    if (nextHead == queueTail) { // Cola llena
        portEXIT_CRITICAL(&queueMux);
        return false;
    }
    commandQueue[queueHead].reg = reg;
    commandQueue[queueHead].value = value;
    queueHead = nextHead;
    portEXIT_CRITICAL(&queueMux);
    return true;
}


void processModbusQueue() {
    while(queueTail != queueHead) {  // mientras haya comandos pendientes
        portENTER_CRITICAL(&queueMux);
        ModbusCommand cmd = commandQueue[queueTail];
        queueTail = (queueTail + 1) % MAX_COMMANDS;
        portEXIT_CRITICAL(&queueMux);


        Serial.printf("Wrote %d to register %d\n", cmd.value, cmd.reg);
    }
}