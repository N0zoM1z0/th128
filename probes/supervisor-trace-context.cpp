void ScreenshotDebugLog(const char *format, ...);
typedef void (__cdecl *SupervisorTrace)(const char *, ...);

extern "C" SupervisorTrace __stdcall SupervisorTraceProbe()
{
    return ScreenshotDebugLog;
}
