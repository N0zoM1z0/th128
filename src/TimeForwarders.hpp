#pragma once

#include <time.h>

namespace th128 {
struct tm *GetLocalCalendarTime(const time_t *timestamp);
time_t GetCalendarTime(time_t *timestamp);
}
