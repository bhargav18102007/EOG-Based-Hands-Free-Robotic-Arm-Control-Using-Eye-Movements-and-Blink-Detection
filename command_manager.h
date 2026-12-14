#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

#include <stdint.h>
#include "system_types.h"

namespace command_manager {

bool begin(uint32_t confirmationTimeoutMs);
void onBlink(uint32_t timestampUs);
void onMovement(app::EyeDirection direction, uint32_t timestampUs);
app::CommandStatus update(uint32_t nowMs);
bool hasPending();
void cancelPending();
bool takeApproved(app::RobotCommand& command);

} // namespace command_manager

#endif // COMMAND_MANAGER_H
