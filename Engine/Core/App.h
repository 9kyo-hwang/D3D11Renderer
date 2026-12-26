#pragma once

class App
{
public:
    inline static double GetCurrentTime() { return _currentTime; }
    inline static void SetCurrentTime(double seconds) { _currentTime = seconds; }
    inline static double GetLastTime() { return _lastTime; }
    inline static void UpdateLastTime() { _lastTime = _currentTime; }
    inline static double GetDeltaTime() { return _deltaTime; }
    inline static void SetDeltaTime(double seconds) { _deltaTime = seconds; }

private:
    inline static double _currentTime = 0.0;  // 이번 프레임 기준 시각
    inline static double _lastTime = 0.0;     // 이전 프레임 기준 시각
    inline static double _deltaTime = 0.0;    // 이번 프레임에 적용할 경과 시간
};

