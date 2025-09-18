#ifndef HARDRESET_H
#define HARDRESET_H

#include <Arduino.h>
#include "common.h"

// Static hasReset flag (doesn’t change across filesystem)
extern bool hasReset;

// Functions for power and reset handling
void initPower();
void updatePower();

#endif
