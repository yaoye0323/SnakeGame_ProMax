#ifndef TIMESYSTEM_H
#define TIMESYSTEM_H
#include <chrono>

class TimeSystem {
public:
    TimeSystem();
    bool Tick();
    void UpdateInterval(int level);
    void Reset();

private:
    std::chrono::steady_clock::time_point m_lastTime;
    long long m_intervalMs;
};

#endif