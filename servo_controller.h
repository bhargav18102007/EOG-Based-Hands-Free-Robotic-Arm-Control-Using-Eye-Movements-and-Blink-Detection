#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <stddef.h>
#include <stdint.h>
#include "system_types.h"

namespace servo_controller {

bool begin(
    const app::ServoPinMap& pins,
    const app::JointLimits* limits,
    size_t count
);

bool moveTo(const app::RobotCommand& command);
void stop();
bool resume();
bool update(uint32_t nowMs);
bool isMoving();

} // namespace servo_controller

#endif // SERVO_CONTROLLER_H
