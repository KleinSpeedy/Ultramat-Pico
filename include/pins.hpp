#pragma once

// Pin definitions for Raspberry Pi Pico stepper control (CNC Shield + TMC2208)


// === X Axis ===
#define X_STEP_PIN   2   // Pico GPIO2 -> CNC Shield X-STEP
#define X_DIR_PIN    3   // Pico GPIO3 -> CNC Shield X-DIR

// === Y Axis ===
#define Y_STEP_PIN   4   // Pico GPIO4 -> CNC Shield Y-STEP
#define Y_DIR_PIN    5   // Pico GPIO5 -> CNC Shield Y-DIR

// === Enable (shared by all drivers) ===
#define ENABLE_PIN   6   // Pico GPIO6 -> CNC Shield EN (active LOW)

// === Optional: Z axis (uncomment if used) ===
// #define Z_STEP_PIN   7
// #define Z_DIR_PIN    8

// === Optional: A axis / 2nd Y axis (CNC shield supports this) ===
// #define A_STEP_PIN   9
// #define A_DIR_PIN    10

// === Notes ===
// - All STEP pins connect to STEP inputs on driver sockets
// - All DIR pins connect to DIR inputs
// - ENABLE is active LOW: drive low to enable motors
// - Ground of Pico must be tied to CNC shield GND
