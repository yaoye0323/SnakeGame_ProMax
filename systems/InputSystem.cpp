#include "../include/InputSystem.h"
#include <conio.h>

InputSystem::InputSystem() : m_lastLegalDir(Direction::RIGHT), m_lastFuncKey(0) {}

void InputSystem::UpdateInput() {
    Direction nextDir = m_lastLegalDir;
    
    // 核心逻辑：高频轮询缓冲区所有按键
    while (_kbhit()) {
        int key = _getch();
        if (key == 0 || key == 224) { // 处理方向键
            key = _getch(); 
            Direction inputDir = Direction::NONE;
            switch (key) {
                case 72: inputDir = Direction::UP; break;
                case 80: inputDir = Direction::DOWN; break;
                case 75: inputDir = Direction::LEFT; break;
                case 77: inputDir = Direction::RIGHT; break;
            }
            if (inputDir != Direction::NONE && !IsOpposite(inputDir, m_lastLegalDir)) {
                nextDir = inputDir; // 最新合法方向覆盖
            }
        } else {
            // 处理 WASD 和 功能键
            Direction inputDir = Direction::NONE;
            if (key == 'w' || key == 'W') inputDir = Direction::UP;
            else if (key == 's' || key == 'S') inputDir = Direction::DOWN;
            else if (key == 'a' || key == 'A') inputDir = Direction::LEFT;
            else if (key == 'd' || key == 'D') inputDir = Direction::RIGHT;
            
            if (inputDir != Direction::NONE) {
                if (!IsOpposite(inputDir, m_lastLegalDir)) {
                    nextDir = inputDir;
                }
            } else {
                m_lastFuncKey = key; // 存入功能键缓冲区（P, S, L, R, X等）
            }
        }
    }
    m_lastLegalDir = nextDir;
}

Direction InputSystem::GetLastLegalDirection() const { return m_lastLegalDir; }
int InputSystem::GetLastFuncKey() const { return m_lastFuncKey; }
void InputSystem::ClearFuncKey() { m_lastFuncKey = 0; }
void InputSystem::SetDirection(Direction dir) { m_lastLegalDir = dir; }
void InputSystem::Reset() { m_lastLegalDir = Direction::RIGHT; m_lastFuncKey = 0; }

bool InputSystem::IsOpposite(Direction d1, Direction d2) const {
    if (d1 == Direction::UP && d2 == Direction::DOWN) return true;
    if (d1 == Direction::DOWN && d2 == Direction::UP) return true;
    if (d1 == Direction::LEFT && d2 == Direction::RIGHT) return true;
    if (d1 == Direction::RIGHT && d2 == Direction::LEFT) return true;
    return false;
}