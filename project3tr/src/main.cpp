#include <Arduino.h>
#include "SPIFFS.h"

void setup() {

  Serial.begin(115200);
  delay(2000);

  Serial.println("================================");
  Serial.println("ESP32 FLASH TEST");
  Serial.println("================================");

  // =========================
  // FLASH INFO
  // =========================

  Serial.print("Flash Chip Size: ");
  Serial.print(ESP.getFlashChipSize() / (1024 * 1024));
  Serial.println(" MB");

  Serial.print("Flash Speed: ");
  Serial.print(ESP.getFlashChipSpeed() / 1000000);
  Serial.println(" MHz");

  // =========================
  // PSRAM CHECK
  // =========================

  if(psramFound()) {

    Serial.println("PSRAM FOUND");

    Serial.print("PSRAM Size: ");
    Serial.print(ESP.getPsramSize() / (1024 * 1024));
    Serial.println(" MB");

  } else {

    Serial.println("NO PSRAM");
  }

  // =========================
  // SPIFFS TEST
  // =========================

  Serial.println("\nMounting SPIFFS...");

  if(!SPIFFS.begin(true)) {

    Serial.println("SPIFFS FAILED");
    return;
  }

  Serial.println("SPIFFS OK");

  // =========================
  // WRITE FILE
  // =========================

  File file = SPIFFS.open("/test.txt", FILE_WRITE);

  if(!file) {

    Serial.println("FAILED TO OPEN FILE");

  } else {

    file.println("ESP32 FLASH WORKING");
    file.close();

    Serial.println("WRITE SUCCESS");
  }

  // =========================
  // READ FILE
  // =========================

  file = SPIFFS.open("/test.txt");

  if(!file) {

    Serial.println("FAILED TO READ FILE");

  } else {

    Serial.println("\nFILE CONTENT:");

    while(file.available()) {

      Serial.write(file.read());
    }

    file.close();
  }

  Serial.println("\n\nFLASH TEST DONE");
}

void loop() {

}