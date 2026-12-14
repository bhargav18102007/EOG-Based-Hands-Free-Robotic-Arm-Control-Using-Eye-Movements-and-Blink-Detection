#ifndef EYE_CLASSIFIER_H
#define EYE_CLASSIFIER_H

#include <stdint.h>
#include "system_types.h"

namespace eye_classifier {

bool begin();
app::EyeDirection update(const app::ProcessedEOG& sample, uint32_t timestampUs);

} // namespace eye_classifier

#endif // EYE_CLASSIFIER_H
