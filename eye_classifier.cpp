#include "eye_classifier.h"

namespace eye_classifier {

namespace {

bool initialized = false;
float baseline = 0.0f;
uint32_t lastEventUs = 0;
constexpr float MOVEMENT_THRESHOLD_ADC = 170.0f;
constexpr uint32_t MOVEMENT_COOLDOWN_US = 500000;

} // namespace

bool begin() {
    initialized = true;
    baseline = 0.0f;
    lastEventUs = 0;
    return true;
}

app::EyeDirection update(const app::ProcessedEOG& sample, uint32_t timestampUs) {
    if (!initialized || !sample.valid) {
        return app::EyeDirection::NONE;
    }

    if (baseline == 0.0f) {
        baseline = sample.value;
        return app::EyeDirection::NONE;
    }

    const float deviation = sample.value - baseline;

    if (static_cast<uint32_t>(timestampUs - lastEventUs) < MOVEMENT_COOLDOWN_US) {
        return app::EyeDirection::NONE;
    }

    app::EyeDirection result = app::EyeDirection::NONE;

    if (deviation > MOVEMENT_THRESHOLD_ADC) {
        result = app::EyeDirection::RIGHT;
    } else if (deviation < -MOVEMENT_THRESHOLD_ADC) {
        result = app::EyeDirection::LEFT;
    }

    if (result != app::EyeDirection::NONE) {
        lastEventUs = timestampUs;
    }

    // Slowly follow the resting baseline without erasing a strong movement.
    if (result == app::EyeDirection::NONE) {
        baseline = (0.992f * baseline) + (0.008f * sample.value);
    }

    return result;
}

} // namespace eye_classifier
