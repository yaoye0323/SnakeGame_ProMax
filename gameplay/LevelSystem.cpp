#include "../include/LevelSystem.h"

LevelSystem::LevelSystem() : m_score(0), m_level(1), m_topScore(0) {}

void LevelSystem::AddScore(int pts) {
    m_score += pts; 
    m_level = (m_score / 50) + 1;
    
    // 【核心玩法还原】50分后生成尖刺
    if (m_score >= 50 && m_spikes.empty()) {
        SpawnSpikes();
    }
}

void LevelSystem::SpawnSpikes() {
    // 生成两个初始尖刺
    m_spikes.push_back({{1, 5}, 1});                   // 靠左生成，向右移动
    m_spikes.push_back({{STAGE_WIDTH - 2, 15}, -1});   // 靠右生成，向左移动
}

void LevelSystem::UpdateSpikes() {
    if (m_spikes.empty()) return;
    
    // 尖刺平行移动逻辑
    for (auto& s : m_spikes) {
        s.pos.x += s.dir;
        // 碰到地图左右边界则反弹
        if (s.pos.x <= 0 || s.pos.x >= STAGE_WIDTH - 1) {
            s.dir *= -1;
        }
    }
}

void LevelSystem::Reset() { 
    m_score = 0; 
    m_level = 1; 
    m_spikes.clear(); // 重置时清空尖刺
}

bool LevelSystem::CheckNewRecord() { 
    if (m_score > m_topScore) { 
        m_topScore = m_score; 
        return true; 
    } 
    return false; 
}

int LevelSystem::GetScore() const { return m_score; }
int LevelSystem::GetLevel() const { return m_level; }
int LevelSystem::GetTopScore() const { return m_topScore; }
const std::vector<Spike>& LevelSystem::GetSpikes() const { return m_spikes; }

void LevelSystem::SetScore(int s) { m_score = s; }
void LevelSystem::SetLevel(int l) { m_level = l; }
void LevelSystem::LoadTopScore(int ts) { m_topScore = ts; }