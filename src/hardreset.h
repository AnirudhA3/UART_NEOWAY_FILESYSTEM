#ifndef HARDRESET_H
#define HARDRESET_H

#include <Arduino.h>
#include "common.h"

// Declare extern so other files can access this variable
extern bool hasReset;

// Functions for power and reset
void initPower();
void updatePower();

#endif