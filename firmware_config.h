#ifndef FIRMWARE_CONFIG_H
#define FIRMWARE_CONFIG_H

#include <stdint.h>

// =====================================================
// HARDWARE CONFIGURATION
// ESP32 DevKit V1 / ESP32-WROOM
// =====================================================

// BioAmp EXG Pill analog output selected by the user.
#ifndef EOG_ADC_GPIO
#define EOG_ADC_GPIO 34
#endif

// Temporary conservative compile/runtime limits.
// Replace only after mechanically measuring every joint at low speed.
#ifndef BASE_MIN_DEG
#define BASE_MIN_DEG 30
#endif
#ifndef BASE_MAX_DEG
#define BASE_MAX_DEG 150
#endif

#ifndef SHOULDER_MIN_DEG
#define SHOULDER_MIN_DEG 30
#endif
#ifndef SHOULDER_MAX_DEG
#define SHOULDER_MAX_DEG 150
#endif

#ifndef ELBOW_MIN_DEG
#define ELBOW_MIN_DEG 30
#endif
#ifndef ELBOW_MAX_DEG
#define ELBOW_MAX_DEG 150
#endif

#ifndef WRIST_MIN_DEG
#define WRIST_MIN_DEG 30
#endif
#ifndef WRIST_MAX_DEG
#define WRIST_MAX_DEG 150
#endif

#ifndef WRIST_ROLL_MIN_DEG
#define WRIST_ROLL_MIN_DEG 30
#endif
#ifndef WRIST_ROLL_MAX_DEG
#define WRIST_ROLL_MAX_DEG 150
#endif

#ifndef GRIPPER_MIN_DEG
#define GRIPPER_MIN_DEG 30
#endif
#ifndef GRIPPER_MAX_DEG
#define GRIPPER_MAX_DEG 150
#endif

#if (BASE_MIN_DEG < 0) || (BASE_MAX_DEG > 180) || (BASE_MIN_DEG >= BASE_MAX_DEG)
#error "Invalid base joint limits."
#endif
#if (SHOULDER_MIN_DEG < 0) || (SHOULDER_MAX_DEG > 180) || (SHOULDER_MIN_DEG >= SHOULDER_MAX_DEG)
#error "Invalid shoulder joint limits."
#endif
#if (ELBOW_MIN_DEG < 0) || (ELBOW_MAX_DEG > 180) || (ELBOW_MIN_DEG >= ELBOW_MAX_DEG)
#error "Invalid elbow joint limits."
#endif
#if (WRIST_MIN_DEG < 0) || (WRIST_MAX_DEG > 180) || (WRIST_MIN_DEG >= WRIST_MAX_DEG)
#error "Invalid wrist joint limits."
#endif
#if (WRIST_ROLL_MIN_DEG < 0) || (WRIST_ROLL_MAX_DEG > 180) || (WRIST_ROLL_MIN_DEG >= WRIST_ROLL_MAX_DEG)
#error "Invalid wrist-roll joint limits."
#endif
#if (GRIPPER_MIN_DEG < 0) || (GRIPPER_MAX_DEG > 180) || (GRIPPER_MIN_DEG >= GRIPPER_MAX_DEG)
#error "Invalid gripper joint limits."
#endif

#endif // FIRMWARE_CONFIG_H
