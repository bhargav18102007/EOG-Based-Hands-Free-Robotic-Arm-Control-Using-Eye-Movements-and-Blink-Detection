#include "blink_detector.h"

namespace blink_detector {

namespace {

bool initialized = false;
float baseline = 0.0f;
uint32_t lastDetectionUs = 0;
uint8_t aboveCount = 0;
constexpr float BLINK_DEVIATION_ADC = 260.0f;
constexpr uint8_t BLINK_REQUIRED_SAMPLES = 2;
constexpr uint32_t BLINK_COOLDOWN_US = 600000;

} // namespace

bool begin() {
    initialized = true;
    baseline = 0.0f;
    lastDetectionUs = 0;
    aboveCount = 0;
    return true;
}

bool update(const app::ProcessedEOG& sample, uint32_t timestampUs) {
    if (!initialized || !sample.valid) {
        return false;
    }

    if (baseline == 0.0f) {
        baseline = sample.value;
        return false;
    }

    if (baseline < 1.0f) {
        baseline = sample.value;
    }

    baseline = (0.995f * baseline) + (0.005f * sample.value);

    if (static_cast<uint32_t>(timestampUs - lastDetectionUs) < BLINK_COOLDOWN_US) {
        aboveCount = 0;
        return false;
    }

    const float deviation = sample.value - baseline;

    if (deviation > BLINK_DEVIATION_ADC || deviation < -BLINK_DEVIATION_ADC) {
        if (aboveCount < 255) {
            ++aboveCount;
        }
    } else {
        aboveCount = 0;
    }

    if (aboveCount >= BLINK_REQUIRED_SAMPLES) {
        aboveCount = 0;
        lastDetectionUs = timestampUs;
        return true;
    }

    return false;
}

} // namespace blink_detector
