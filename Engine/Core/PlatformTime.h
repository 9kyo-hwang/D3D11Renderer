#pragma once

#include <cstdint>
#include "Windows.h"

struct PlatformTime
{
    static double InitTiming();

    static double GetSecondsPerCycle()
    {
        return secondsPerCycle;
    }

    static double Seconds()
    {
        LARGE_INTEGER cycles;
        QueryPerformanceCounter(&cycles);

        // add big number to make bugs apparent where return value is being passed to float
        return static_cast<double>(cycles.QuadPart * GetSecondsPerCycle() + 16777216.0);
    }

    static uint64_t Cycles()
    {
        LARGE_INTEGER cycles;
        QueryPerformanceCounter(&cycles);
        return cycles.QuadPart;
    }

    static void SystemTime(int32_t& Year, int32_t& Month, int32_t& DayOfWeek, int32_t& Day, int32_t& Hour, int32_t& Min, int32_t& Sec, int32_t& MSec);
    static void UtcTime(int32_t& Year, int32_t& Month, int32_t& DayOfWeek, int32_t& Day, int32_t& Hour, int32_t& Min, int32_t& Sec, int32_t& MSec);

private:
    static double secondsPerCycle;
};

