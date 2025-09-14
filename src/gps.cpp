#include "gps.h"

// Extern declarations from common.h
extern ModuleConfig neoway;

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
String readResponse() {
    String response = "";
    unsigned long startTime = millis();

    while (millis() - startTime < neoway.responseTimeout) {
        if (Serial2.available()) {
            char buffer[256];
            int len = Serial2.readBytes(buffer, sizeof(buffer) - 1);
            buffer[len] = '\0';
            response += String(buffer);
            startTime = millis(); // reset timeout if data is coming in
        }
        if (response.indexOf("\r\n") != -1) {
            break;
        }
    }
    return response;
}

// Send a command and retry up to 3 times if response is invalid
bool sendCommandWithRetry(String cmd) {
    for (int i = 0; i < 3; i++) {
        while (Serial2.available()) Serial2.read();
        Serial2.println(cmd);
        Serial.println("Sent: " + cmd);

        unsigned long start = millis();
        while (millis() - start < neoway.commandGap) {}

        String resp = readResponse();
        Serial.println("Response: " + resp);

        if (resp.length() > 0 && resp.indexOf("\r\n") != -1) {
            return true;
        }
    }
    return false;
}

// Update GPS state machine
void updateGPS() {
    unsigned long now = millis();

    switch (gpsStep) {
        case 0:
            if (sendCommandWithRetry("AT$MYGPSPWR=1")) {
                gpsStep++;
                lastCmdTime = now;
            }
            break;
        case 1:
            if (now - lastCmdTime >= neoway.commandGap) {
                if (sendCommandWithRetry("AT+CSQ")) {
                    gpsStep++;
                    lastCmdTime = now;
                }
            }
            break;
        case 2:
            if (now - lastCmdTime >= neoway.commandGap) {
                if (sendCommandWithRetry("AT$MYGPSPOS=0,0")) {
                    gpsStep++;
                    lastCmdTime = now;
                }
            }
            break;
        case 3:
            // GPS commands completed
            break;
    }
}