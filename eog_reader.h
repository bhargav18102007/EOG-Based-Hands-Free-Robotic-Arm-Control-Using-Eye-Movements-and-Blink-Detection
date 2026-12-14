#ifndef EOG_READER_H
#define EOG_READER_H

#include <stdint.h>
#include "system_types.h"

namespace eog_reader {

bool begin(uint8_t adcGpio);
bool sampleDue(uint32_t nowUs);
bool readSample(app::EOGSample& sample);

} // namespace eog_reader

#endif // EOG_READER_H
