#include "signal_filter.h"

namespace signal_filter {

namespace {

bool initialized = false;
float filteredValue = 0.0f;
constexpr float ALPHA = 0.20f;

} // namespace

bool begin() {
    filteredValue = 0.0f;
    initialized = true;
    return true;
}

bool process(const app::EOGSample& raw, app::ProcessedEOG& processed) {
    processed.valid = false;

    if (!initialized || !raw.valid) {
        return false;
    }

    if (filteredValue == 0.0f) {
        filteredValue = static_cast<float>(raw.rawValue);
    } else {
        filteredValue = (ALPHA * static_cast<float>(raw.rawValue)) +
                        ((1.0f - ALPHA) * filteredValue);
    }

    processed.value = filteredValue;
    processed.timestampUs = raw.timestampUs;
    processed.valid = true;
    return true;
}

} // namespace signal_filter
