#ifndef COMMON_H
#define COMMON_H

#include <Arduino.h>

// ================== Module Configuration ==================
struct ModuleConfig {
    int txPin;
    int rxPin;
    int resetPin;
    int powerPin;
    unsigned long baudRate;
    unsigned long responseTimeout;
    unsigned long commandGap;
};

// Extern declaration for the global configuration
extern ModuleConfig neoway;

#endif
