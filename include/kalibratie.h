#pragma once
#include "bord.h"

// Compatibility boundary for the unchanged Hall/CAN driver.
// Calibration is read-only in this milestone.
extern float baseline[NUM_TEGELS][3];
extern bool baselineGereed;
