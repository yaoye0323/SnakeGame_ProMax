#ifndef STATEMACHINE_H
#define STATEMACHINE_H
#include "Common.h"

class StateMachine {
public:
    StateMachine();
    GameState GetCurrentState() const;
    void SetState(GameState newState);
    bool IsInState(GameState state) const;

private:
    GameState m_currentState;
};

#endif