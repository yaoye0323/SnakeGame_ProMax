#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H
#include "Common.h"

class InputSystem {
public:
    InputSystem();
    void UpdateInput(); // 每帧调用，高频捕获
    Direction GetLastLegalDirection() const;
    int GetLastFuncKey() const; // 获取本帧捕获的功能键
    void ClearFuncKey();        // 处理完功能键后清除
    void SetDirection(Direction dir);
    void Reset();

private:
    bool IsOpposite(Direction d1, Direction d2) const;
    Direction m_lastLegalDir;
    int m_lastFuncKey; // 暂存 P, S, L, R 等按键
};

#endif