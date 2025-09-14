#include "hardreset.h"

// Configuration defined here
ModuleConfig neoway = {
    .txPin=17,
    .rxPin=16,
    .resetPin=32,
    .powerPin=33,
    .baudRate=115200,
    .responseTimeout=700,
    .commandGap=3000
};

bool hasReset = false;
unsigned long prevMillis = 0;
const unsigned long powerOnHold = 1000;
const unsigned long resetHold = 50;

static bool initialized = false;
static bool waitAfterReset = false;
static unsigned long resetStartTime = 0;

void powerOn() {
    digitalWrite(neoway.powerPin, HIGH);
    prevMillis = millis();
    while (millis() - prevMillis < powerOnHold) {}
    digitalWrite(neoway.powerPin, LOW);
    Serial.println("Power ON sequence executing");
}

void resetModule() {
    digitalWrite(neoway.resetPin, LOW);
    prevMillis = millis();
    while (millis() - prevMillis < resetHold) {}
    digitalWrite(neoway.resetPin, HIGH);
    Serial.println("Reset sequence executing");
    Serial.println("Neoway ON");
}

void sendAT() {
    Serial2.println("AT");
    Serial.println("Sent: AT");
}

void initPower() {
    pinMode(neoway.powerPin, OUTPUT);
    pinMode(neoway.resetPin, OUTPUT);
    digitalWrite(neoway.resetPin, HIGH);
    digitalWrite(neoway.powerPin, LOW);
}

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
        if (millis() - resetStartTime >= 3000) {
            sendAT();
            hasReset = true;
            waitAfterReset = false;
        }
    }
}
