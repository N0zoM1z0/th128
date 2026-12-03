#include "TimeForwarders.hpp"

namespace th128 {
struct tm *GetLocalCalendarTime(const time_t *timestamp)
{
    return localtime(timestamp);
}

time_t GetCalendarTime(time_t *timestamp)
{
    return time(timestamp);
}
}
