#ifndef BLINK_DETECTOR_H
#define BLINK_DETECTOR_H

#include <stdint.h>
#include "system_types.h"

namespace blink_detector {

bool begin();
bool update(const app::ProcessedEOG& sample, uint32_t timestampUs);

} // namespace blink_detector

#endif // BLINK_DETECTOR_H
