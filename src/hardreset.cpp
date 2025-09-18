#include "hardreset.h"

// Configuration definition
ModuleConfig neoway = {
    .txPin = 17,
    .rxPin = 16,
    .resetPin = 32,
    .powerPin = 33,
    .baudRate = 115200,
    .responseTimeout = 1000,
    .commandGap = 2000
};

// Static variables for power/reset timing
bool hasReset = false;
static unsigned long prevMillis = 0;
static bool initialized = false;
static bool waitAfterReset = false;
static unsigned long resetStartTime = 0;

// Power and reset durations
const unsigned long powerOnHold = 1000;
const unsigned long resetHold = 50;

// Power key sequence
void powerOn() {
    digitalWrite(neoway.powerPin, HIGH);
    prevMillis = millis();
    while (millis() - prevMillis < powerOnHold) {}
    digitalWrite(neoway.powerPin, LOW);
    Serial.println("Power ON sequence executing");
}

// Reset key sequence
void resetModule() {
    digitalWrite(neoway.resetPin, LOW);
    prevMillis = millis();
    while (millis() - prevMillis < resetHold) {}
    digitalWrite(neoway.resetPin, HIGH);
    Serial.println("Reset sequence executing");
    Serial.println("Neoway ON");
}

// Send AT command and check for OK
bool sendAT() {
    const int maxRetries = 3;
    for (int attempt = 1; attempt <= maxRetries; attempt++) {
        while (Serial2.available()) Serial2.read();
        Serial2.println("AT");
        Serial.println("Sent: AT");

        unsigned long start = millis();
        String response = "";
        while (millis() - start < 3000) {  // 3s non-blocking wait before reading
            if (Serial2.available()) {
                char buffer[256];
                int len = Serial2.readBytes(buffer, sizeof(buffer)-1);
                buffer[len] = '\0';
                response += String(buffer);
            }
        }

        Serial.println("Response: " + response);
        if (response.indexOf("OK") != -1) {
            return true;
        }
    }
    return false;
}

// Initialize power pins
void initPower() {
    pinMode(neoway.powerPin, OUTPUT);
    pinMode(neoway.resetPin, OUTPUT);
    digitalWrite(neoway.resetPin, HIGH);
    digitalWrite(neoway.powerPin, LOW);
}

// Update power and handle hard reset sequence
void updatePower() {
    if (!initialized) {
        powerOn();
        if (!hasReset) {
            resetModule();
            resetStartTime = millis();
            waitAfterReset = true;
        }
        initialized = true;
    }

    if (waitAfterReset) {
        if (millis() - resetStartTime >= 3000) { // 3s gap
            if (sendAT()) {
                hasReset = true;
            } else {
                // If AT fails after retries → hard reset again
                initialized = false;
                waitAfterReset = false;
                hasReset = false;
            }
            waitAfterReset = false;
        }
    }
}
