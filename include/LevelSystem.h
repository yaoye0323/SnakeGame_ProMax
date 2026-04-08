#ifndef LEVELSYSTEM_H
#define LEVELSYSTEM_H
#include "Common.h"
#include <vector>

class LevelSystem {
public:
    LevelSystem();
    void AddScore(int pts);
    void Reset();
    bool CheckNewRecord();
    void UpdateSpikes(); // 更新尖刺位置
    
    int GetScore() const;
    int GetLevel() const;
    int GetTopScore() const;
    const std::vector<Spike>& GetSpikes() const; // 获取尖刺
    
    void SetScore(int s);
    void SetLevel(int l);
    void LoadTopScore(int ts);

private:
    void SpawnSpikes(); // 生成尖刺

    int m_score;
    int m_level;
    int m_topScore;
    std::vector<Spike> m_spikes;
};

#endif