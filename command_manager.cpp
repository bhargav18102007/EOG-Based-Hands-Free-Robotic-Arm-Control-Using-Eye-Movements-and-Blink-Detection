#include <Arduino.h>
#include "command_manager.h"

namespace command_manager {

namespace {

bool initialized = false;
app::CommandStatus status = app::CommandStatus::IDLE;
app::EyeDirection pendingDirection = app::EyeDirection::NONE;
uint32_t confirmationTimeoutMs = 3000;
uint32_t pendingStartedMs = 0;
app::RobotCommand approvedCommand{};
bool approvedAvailable = false;

void makeApprovedCommand(app::EyeDirection direction) {
    approvedCommand = app::RobotCommand{};

    // Conservative temporary movements: move the base or wrist while preserving
    // the initialized midpoint for all joints not selected by the direction.
    switch (direction) {
        case app::EyeDirection::LEFT:
            approvedCommand.jointAngles[0] = 20;
            break;
        case app::EyeDirection::RIGHT:
            approvedCommand.jointAngles[0] = 160;
            break;
        case app::EyeDirection::UP:
            approvedCommand.jointAngles[1] = 160;
            break;
        case app::EyeDirection::DOWN:
            approvedCommand.jointAngles[1] = 20;
            break;
        default:
            break;
    }

    // The remaining joints use safe compile-only midpoint positions.
    approvedCommand.jointAngles[0] = direction == app::EyeDirection::LEFT ? 20 :
                                     direction == app::EyeDirection::RIGHT ? 160 :
                                     approvedCommand.jointAngles[0];
    approvedCommand.jointAngles[1] = direction == app::EyeDirection::UP ? 160 :
                                     direction == app::EyeDirection::DOWN ? 20 :
                                     approvedCommand.jointAngles[1];

    for (size_t i = 2; i < app::JOINT_COUNT; ++i) {
        approvedCommand.jointAngles[i] = 90;
    }

    if (direction == app::EyeDirection::LEFT || direction == app::EyeDirection::RIGHT) {
        for (size_t i = 1; i < app::JOINT_COUNT; ++i) {
            if (i >= 1) approvedCommand.jointAngles[i] = 90;
        }
    }
}

} // namespace

bool begin(uint32_t timeoutMs) {
    initialized = true;
    confirmationTimeoutMs = timeoutMs;
    status = app::CommandStatus::IDLE;
    pendingDirection = app::EyeDirection::NONE;
    approvedAvailable = false;
    approvedCommand = app::RobotCommand{};
    for (size_t i = 0; i < app::JOINT_COUNT; ++i) {
        approvedCommand.jointAngles[i] = 90;
    }
    return true;
}

void onBlink(uint32_t timestampUs) {
    (void)timestampUs;
    if (!initialized) {
        return;
    }

    if (status == app::CommandStatus::PENDING && pendingDirection != app::EyeDirection::NONE) {
        makeApprovedCommand(pendingDirection);
        approvedAvailable = true;
        status = app::CommandStatus::APPROVED;
    }
}

void onMovement(app::EyeDirection direction, uint32_t timestampUs) {
    (void)timestampUs;
    if (!initialized || direction == app::EyeDirection::NONE) {
        return;
    }

    if (status == app::CommandStatus::IDLE) {
        pendingDirection = direction;
        pendingStartedMs = millis();
        status = app::CommandStatus::PENDING;
    }
}

app::CommandStatus update(uint32_t nowMs) {
    if (!initialized) {
        return app::CommandStatus::IDLE;
    }

    if (status == app::CommandStatus::PENDING &&
        static_cast<uint32_t>(nowMs - pendingStartedMs) >= confirmationTimeoutMs) {
        status = app::CommandStatus::TIMED_OUT;
        pendingDirection = app::EyeDirection::NONE;
        return app::CommandStatus::TIMED_OUT;
    }

    return status;
}

bool hasPending() {
    return status == app::CommandStatus::PENDING;
}

void cancelPending() {
    status = app::CommandStatus::IDLE;
    pendingDirection = app::EyeDirection::NONE;
    approvedAvailable = false;
    approvedCommand = app::RobotCommand{};
}

bool takeApproved(app::RobotCommand& command) {
    if (!initialized || !approvedAvailable || status != app::CommandStatus::APPROVED) {
        return false;
    }

    command = approvedCommand;
    approvedAvailable = false;
    status = app::CommandStatus::IDLE;
    pendingDirection = app::EyeDirection::NONE;
    return true;
}

} // namespace command_manager
