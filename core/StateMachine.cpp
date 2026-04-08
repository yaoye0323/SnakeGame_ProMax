#include "../include/StateMachine.h"

StateMachine::StateMachine() : m_currentState(GameState::MENU) {}
GameState StateMachine::GetCurrentState() const { return m_currentState; }
void StateMachine::SetState(GameState newState) { m_currentState = newState; }
bool StateMachine::IsInState(GameState state) const { return m_currentState == state; }