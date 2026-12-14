#include <Arduino.h>
#include "servo_controller.h"
#include "safety_manager.h"

namespace servo_controller {

namespace {

constexpr uint32_t SERVO_FREQUENCY_HZ = 50;
constexpr uint8_t SERVO_RESOLUTION_BITS = 14;
constexpr uint32_t SERVO_TIMER_MAX = (1UL << SERVO_RESOLUTION_BITS);
constexpr uint32_t SERVO_PERIOD_US = 20000;
constexpr uint32_t SERVO_MIN_PULSE_US = 500;
constexpr uint32_t SERVO_MAX_PULSE_US = 2400;
constexpr uint32_t SERVO_STEP_INTERVAL_MS = 20;

uint8_t servoPins[app::JOINT_COUNT] = {};
app::JointLimits servoLimits[app::JOINT_COUNT] = {};
uint16_t currentAngles[app::JOINT_COUNT] = {};
uint16_t targetAngles[app::JOINT_COUNT] = {};
uint32_t lastStepMs = 0;
bool initialized = false;
bool stopped = false;

uint32_t pulseDuty(uint16_t angleDegrees) {
    uint32_t pulseUs = SERVO_MIN_PULSE_US +
        ((uint32_t)(SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US) * angleDegrees) / 180UL;

    return (SERVO_TIMER_MAX * pulseUs) / SERVO_PERIOD_US;
}

void writeServo(size_t index, uint16_t angleDegrees) {
    uint16_t limited = angleDegrees;

    if (limited < servoLimits[index].minimumDegrees) {
        limited = servoLimits[index].minimumDegrees;
    }
    if (limited > servoLimits[index].maximumDegrees) {
        limited = servoLimits[index].maximumDegrees;
    }

    ledcWrite(servoPins[index], pulseDuty(limited));
    currentAngles[index] = limited;
}

} // namespace

bool begin(
    const app::ServoPinMap& pins,
    const app::JointLimits* limits,
    size_t count
) {
    if (limits == nullptr || count != app::JOINT_COUNT) {
        return false;
    }

    const uint8_t pinArray[app::JOINT_COUNT] = {
        pins.base,
        pins.shoulder,
        pins.elbow,
        pins.wrist,
        pins.wristRoll,
        pins.gripper
    };

    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        if (limits[i].minimumDegrees >= limits[i].maximumDegrees ||
            limits[i].maximumDegrees > 180) {
            return false;
        }

        servoPins[i] = pinArray[i];
        servoLimits[i] = limits[i];

        if (!ledcAttach(servoPins[i], SERVO_FREQUENCY_HZ, SERVO_RESOLUTION_BITS)) {
            return false;
        }

        const uint16_t midpoint = (servoLimits[i].minimumDegrees +
                                   servoLimits[i].maximumDegrees) / 2U;
        currentAngles[i] = midpoint;
        targetAngles[i] = midpoint;
        ledcWrite(servoPins[i], pulseDuty(midpoint));
    }

    initialized = true;
    stopped = false;
    lastStepMs = millis();
    return true;
}

bool moveTo(const app::RobotCommand& command) {
    if (!initialized || stopped) {
        return false;
    }

    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        if (command.jointAngles[i] < servoLimits[i].minimumDegrees ||
            command.jointAngles[i] > servoLimits[i].maximumDegrees) {
            return false;
        }
        targetAngles[i] = command.jointAngles[i];
    }

    lastStepMs = millis();
    return true;
}

void stop() {
    stopped = true;
    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        targetAngles[i] = currentAngles[i];
    }
}

bool resume() {
    if (!initialized) {
        return false;
    }
    stopped = false;
    lastStepMs = millis();
    return true;
}

bool update(uint32_t nowMs) {
    if (!initialized) {
        return false;
    }

    if (stopped) {
        return true;
    }

    if (static_cast<uint32_t>(nowMs - lastStepMs) < SERVO_STEP_INTERVAL_MS) {
        return true;
    }

    lastStepMs = nowMs;

    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        if (currentAngles[i] == targetAngles[i]) {
            continue;
        }

        if (currentAngles[i] < targetAngles[i]) {
            uint16_t next = currentAngles[i] + 1U;
            if (next > targetAngles[i]) {
                next = targetAngles[i];
            }
            writeServo(i, next);
        } else {
            uint16_t next = currentAngles[i] - 1U;
            if (next < targetAngles[i]) {
                next = targetAngles[i];
            }
            writeServo(i, next);
        }
    }

    return true;
}

bool isMoving() {
    if (!initialized) {
        return false;
    }

    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        if (currentAngles[i] != targetAngles[i]) {
            return true;
        }
    }

    return false;
}

} // namespace servo_controller
