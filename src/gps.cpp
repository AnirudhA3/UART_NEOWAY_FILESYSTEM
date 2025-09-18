#include "gps.h"

// Extern configuration
extern ModuleConfig neoway;

// GPS state variables
static int gpsStep = 0;
static unsigned long lastCmdTime = 0;
static int retryCount = 0;

// Initialize GPS state
void initGPS() {
    gpsStep = 0;
    lastCmdTime = millis();
    retryCount = 0;
}

// Read response from module
String readResponse(unsigned long timeout = 700) {
    String response = "";
    unsigned long startTime = millis();

    while (millis() - startTime < timeout) {
        if (Serial2.available()) {
            char buffer[256];
            int len = Serial2.readBytes(buffer, sizeof(buffer)-1);
            buffer[len] = '\0';
            response += String(buffer);
            startTime = millis(); // reset timeout if new data
        }
        if (response.indexOf("\r\n") != -1) break;
    }
    return response;
}

// Send command with optional retries
bool sendCommandWithRetry(String cmd, int maxRetries = 3) {
    for (int i = 0; i < maxRetries; i++) {
        while (Serial2.available()) Serial2.read();
        Serial2.println(cmd);
        Serial.println("Sent: " + cmd);

        unsigned long start = millis();
        while (millis() - start < neoway.commandGap) {}

        String resp = readResponse();
        Serial.println("Response: " + resp);

        if (resp.indexOf("OK") != -1 || cmd != "AT$MYGPSPWR=1") return true;
    }
    return false;
}

// GPS state machine
void updateGPS() {
    unsigned long now = millis();

    switch (gpsStep) {
        case 0: // GPSPWR
            if (sendCommandWithRetry("AT$MYGPSPWR=1")) {
                gpsStep++;
                lastCmdTime = now;
            }
            break;
        case 1: // CSQ
            if (now - lastCmdTime >= neoway.commandGap) {
                sendCommandWithRetry("AT+CSQ", 1);
                gpsStep++;
                lastCmdTime = now;
            }
            break;
        case 2: // MYGPSPOS
            if (now - lastCmdTime >= neoway.commandGap) {
                sendCommandWithRetry("AT$MYGPSPOS=0,0", 1);
                gpsStep++;
                lastCmdTime = now;
            }
            break;
    }
}
