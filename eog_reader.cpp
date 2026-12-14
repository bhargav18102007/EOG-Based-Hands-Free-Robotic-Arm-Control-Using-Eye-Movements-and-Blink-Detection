#include <Arduino.h>
#include "eog_reader.h"

namespace eog_reader {

namespace {

constexpr uint32_t SAMPLE_PERIOD_US = 13333;
uint8_t configuredGpio = 0;
uint32_t lastSampleUs = 0;
bool initialized = false;

} // namespace

bool begin(uint8_t adcGpio) {
    configuredGpio = adcGpio;
#if defined(ESP32)
    analogReadResolution(12);
    analogSetPinAttenuation(configuredGpio, ADC_11db);
#endif
    pinMode(configuredGpio, INPUT);
    lastSampleUs = micros();
    initialized = true;
    return true;
}

bool sampleDue(uint32_t nowUs) {
    if (!initialized) {
        return false;
    }

    if (static_cast<uint32_t>(nowUs - lastSampleUs) < SAMPLE_PERIOD_US) {
        return false;
    }

    lastSampleUs = nowUs;
    return true;
}

bool readSample(app::EOGSample& sample) {
    if (!initialized) {
        sample = app::EOGSample{};
        return false;
    }

    sample.rawValue = analogRead(configuredGpio);
    sample.timestampUs = micros();
    sample.valid = sample.rawValue >= 0 && sample.rawValue <= 4095;
    return true;
}

} // namespace eog_reader
