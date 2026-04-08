#include "../include/Snake.h"

Snake::Snake() { Reset(); }

void Snake::Reset() { 
    m_body.clear(); 
    // 初始生成在地图中央
    m_body.push_back({STAGE_WIDTH / 2, STAGE_HEIGHT / 2}); 
    m_body.push_back({STAGE_WIDTH / 2 - 1, STAGE_HEIGHT / 2}); 
    m_body.push_back({STAGE_WIDTH / 2 - 2, STAGE_HEIGHT / 2}); 
}

void Snake::Move(Direction dir) {
    if (dir == Direction::NONE) return;
    
    Point head = m_body.front();
    switch (dir) {
        case Direction::UP: head.y--; break;
        case Direction::DOWN: head.y++; break;
        case Direction::LEFT: head.x--; break;
        case Direction::RIGHT: head.x++; break;
        default: break;
    }
    
    // 【核心玩法还原】穿墙逻辑：利用取模运算使坐标循环
    head.x = (head.x + STAGE_WIDTH) % STAGE_WIDTH;
    head.y = (head.y + STAGE_HEIGHT) % STAGE_HEIGHT;
    
    m_body.push_front(head); 
    m_body.pop_back();
}

void Snake::Grow() { 
    m_body.push_back(m_body.back()); 
}

// 【核心玩法还原】仅检测是否咬到自己
bool Snake::CheckSelfCollision() const {
    for (size_t i = 1; i < m_body.size(); i++) {
        if (m_body[i] == m_body.front()) return true;
    }
    return false;
}

const std::deque<Point>& Snake::GetBody() const { return m_body; }
void Snake::SetBody(const std::deque<Point>& newBody) { m_body = newBody; }