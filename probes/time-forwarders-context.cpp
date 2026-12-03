#include "TimeForwarders.hpp"

extern "C" struct tm *__stdcall TimeForwardersProbe(time_t *stamp, time_t *now)
{
    *now = th128::GetCalendarTime(stamp);
    return th128::GetLocalCalendarTime(stamp);
}
