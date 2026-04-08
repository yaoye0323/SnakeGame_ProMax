#include "../include/TimeSystem.h"

TimeSystem::TimeSystem() : m_intervalMs(200) { 
    m_lastTime = std::chrono::steady_clock::now(); 
}

bool TimeSystem::Tick() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - m_lastTime).count();
    
    if (elapsed >= m_intervalMs) { 
        m_lastTime = now; 
        return true; 
    }
    return false;
}

void TimeSystem::UpdateInterval(int level) { 
    // 基础间隔 200ms，每升 1 级减少 15ms，极限速度限制为 50ms
    m_intervalMs = 200 - (level - 1) * 15;
    if (m_intervalMs < 50) m_intervalMs = 50;
}

void TimeSystem::Reset() { 
    m_intervalMs = 200; 
    m_lastTime = std::chrono::steady_clock::now(); 
}