#include "PlatformTime.h"
#include <stdexcept>

double PlatformTime::secondsPerCycle = 0.0;

double PlatformTime::InitTiming()
{
    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency))
    {
        throw std::runtime_error("QueryPerformanceFrequency failed.");
    }

    secondsPerCycle = 1.0 / (double)frequency.QuadPart;

    return Seconds();
}

void PlatformTime::SystemTime(int32_t& Year, int32_t& Month, int32_t& DayOfWeek, int32_t& Day, int32_t& Hour, int32_t& Min, int32_t& Sec, int32_t& MSec)
{
    SYSTEMTIME st;
    GetLocalTime(&st);

    Year = st.wYear;
    Month = st.wMonth;
    DayOfWeek = st.wDayOfWeek;
    Day = st.wDay;
    Hour = st.wHour;
    Min = st.wMinute;
    Sec = st.wSecond;
    MSec = st.wMilliseconds;
}

void PlatformTime::UtcTime(int32_t& Year, int32_t& Month, int32_t& DayOfWeek, int32_t& Day, int32_t& Hour, int32_t& Min, int32_t& Sec, int32_t& MSec)
{
    SYSTEMTIME st;
    GetSystemTime(&st);

    Year = st.wYear;
    Month = st.wMonth;
    DayOfWeek = st.wDayOfWeek;
    Day = st.wDay;
    Hour = st.wHour;
    Min = st.wMinute;
    Sec = st.wSecond;
    MSec = st.wMilliseconds;
}
