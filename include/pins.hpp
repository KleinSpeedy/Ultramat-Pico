#pragma once

// Pin definitions for Raspberry Pi Pico stepper control (CNC Shield + TMC2208)

// === X Axis ===
#define X_STEP_PIN 2 // Pico GPIO2 (4) -> CNC Shield X-STEP
#define X_DIR_PIN 3  // Pico GPIO3 (5) -> CNC Shield X-DIR

// === Y Axis ===
#define Y_STEP_PIN 4 // Pico GPIO4 (6) -> CNC Shield Y-STEP
#define Y_DIR_PIN 5  // Pico GPIO5 (7) -> CNC Shield Y-DIR

// === Enable (shared by all drivers) ===
#define ENABLE_PIN 6 // Pico GPIO6 (9) -> CNC Shield EN (active LOW)

// === Limit Switches ===
#define X_LIMIT_PIN 14 // Pico GPIO14 (19)
#define Y_LIMIT_PIN 15 // Pico GPIO15 (20)

// === Notes ===
// - All STEP pins connect to STEP inputs on driver sockets
// - All DIR pins connect to DIR inputs
// - ENABLE is active LOW: drive low to enable motors
// - Ground of Pico must be tied to CNC shield GND
