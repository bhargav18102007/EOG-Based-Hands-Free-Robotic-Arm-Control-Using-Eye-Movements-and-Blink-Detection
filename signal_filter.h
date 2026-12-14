#ifndef SIGNAL_FILTER_H
#define SIGNAL_FILTER_H

#include "system_types.h"

namespace signal_filter {

bool begin();
bool process(const app::EOGSample& raw, app::ProcessedEOG& processed);

} // namespace signal_filter

#endif // SIGNAL_FILTER_H
