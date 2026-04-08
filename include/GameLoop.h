#ifndef GAMELOOP_H
#define GAMELOOP_H
#include "Common.h"

class StateMachine;
class InputSystem;
class RenderSystem;
class TimeSystem;
class Snake;
class Food;
class LevelSystem;

class GameLoop {
public:
    GameLoop();
    ~GameLoop();
    void Run();

private:
    void ProcessInput();
    void Update();
    void Render();

    bool m_isRunning;
    StateMachine* m_pState;
    InputSystem* m_pInput;
    RenderSystem* m_pRenderer;
    TimeSystem* m_pTimer;
    Snake* m_pSnake;
    Food* m_pFood;
    LevelSystem* m_pLevel;
};

#endif