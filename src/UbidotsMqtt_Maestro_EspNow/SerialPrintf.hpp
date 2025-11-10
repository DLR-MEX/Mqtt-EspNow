
void debugPrintf(const char* format, ...) {
  if (DEBUG) {
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);  // Formatea el string
    va_end(args);
    Serial.print(buffer);  // Lo imprime como texto plano
  }
}

void plotPrintf(const char* format, ...) {
  if (!DEBUG) {
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    Serial.print(buffer);
  }
}


// Función para imprimir un rango de registros por Serial
void printSelectedRange(float array[], int arraySize) {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n'); // lee hasta salto de línea
    input.trim();

    int commaIndex = input.indexOf(',');
    if (commaIndex > 0) {
      startIndex = input.substring(0, commaIndex).toInt();
      endIndex = input.substring(commaIndex + 1).toInt();

      // Validaciones
      if (startIndex < 0) startIndex = 0;
      if (endIndex >= arraySize) endIndex = arraySize - 1;
      if (endIndex < startIndex) endIndex = startIndex;

      Serial.print("Imprimiendo registros de ");
      Serial.print(startIndex);
      Serial.print(" a ");
      Serial.println(endIndex);
    }
  }
        
      // Imprimir todos los registros en una sola línea separados por coma
      for (int i = startIndex; i <= endIndex; i++) {
        // Imprimir encabezados automáticos para Serial Plotter
        Serial.print("Rg");
        Serial.print(i + 40001);
        Serial.print(":");
        Serial.print(array[i], 3);
        if (i != endIndex) Serial.print(",");
      }
      //Serial.println(); // salto de línea al final
}


