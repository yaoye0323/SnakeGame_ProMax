#include "../include/GameLoop.h"
#include "../include/StateMachine.h"
#include "../include/InputSystem.h"
#include "../include/RenderSystem.h"
#include "../include/TimeSystem.h"
#include "../include/Snake.h"
#include "../include/Food.h"
#include "../include/LevelSystem.h"
#include "../include/SaveSystem.h"

GameLoop::GameLoop() : m_isRunning(true) {
    m_pState = new StateMachine();
    m_pInput = new InputSystem();
    m_pRenderer = new RenderSystem();
    m_pTimer = new TimeSystem();
    m_pSnake = new Snake();
    m_pFood = new Food();
    m_pLevel = new LevelSystem();
    
    // 初始化加载最高分
    m_pLevel->LoadTopScore(SaveSystem::LoadTopScore());
}

GameLoop::~GameLoop() {
    delete m_pState; 
    delete m_pInput; 
    delete m_pRenderer;
    delete m_pTimer; 
    delete m_pSnake; 
    delete m_pFood; 
    delete m_pLevel;
}

void GameLoop::Run() {
    while (m_isRunning) {
        // 1. 高频处理输入（解决延迟的关键）
        ProcessInput();
        
        // 2. 逻辑更新（受计时器控制，随等级提升变快）
        if (m_pState->IsInState(GameState::RUNNING) && m_pTimer->Tick()) {
            Update();
        }
        
        // 3. 渲染输出（双缓冲丝滑显示）
        Render();
    }
}

void GameLoop::ProcessInput() {
    // 每一帧都更新输入缓冲区
    m_pInput->UpdateInput();
    
    // 获取功能性按键（如暂停、存读档）
    int ch = m_pInput->GetLastFuncKey();
    if (ch == 0) return;

    switch (m_pState->GetCurrentState()) {
        case GameState::MENU:
            if (ch == 'l' || ch == 'L') { // 读档进入游戏
                GameSaveData d; 
                if (SaveSystem::LoadGame(d)) {
                    m_pLevel->SetScore(d.currentScore); 
                    m_pLevel->SetLevel(d.currentLevel);
                    m_pInput->SetDirection(d.currentDir); 
                    m_pFood->SetPos(d.foodPos);
                    
                    std::deque<Point> b; 
                    for(int i=0; i<d.bodySize; i++) b.push_back(d.snakeBody[i]);
                    m_pSnake->SetBody(b); 
                    
                    m_pState->SetState(GameState::RUNNING);
                }
            } else { // 任意键开始新游戏
                m_pState->SetState(GameState::RUNNING);
            }
            break;
            
        case GameState::RUNNING:
            if (ch == 'p' || ch == 'P') m_pState->SetState(GameState::PAUSED);
            if (ch == 's' || ch == 'S') { // 存档逻辑
                GameSaveData d; 
                d.bodySize = (int)m_pSnake->GetBody().size();
                for(int i=0; i<d.bodySize; i++) d.snakeBody[i] = m_pSnake->GetBody()[i];
                d.currentDir = m_pInput->GetLastLegalDirection(); 
                d.foodPos = m_pFood->GetPos();
                d.currentScore = m_pLevel->GetScore(); 
                d.currentLevel = m_pLevel->GetLevel();
                SaveSystem::SaveGame(d);
            }
            break;
            
        case GameState::PAUSED:
            if (ch == 'p' || ch == 'P') m_pState->SetState(GameState::RUNNING);
            break;
            
        case GameState::GAME_OVER:
            if (ch == 'r' || ch == 'R') { // 重新开始
                m_pSnake->Reset(); 
                m_pLevel->Reset(); 
                m_pTimer->Reset(); 
                m_pInput->Reset();
                m_pState->SetState(GameState::MENU);
            } else if (ch == 'x' || ch == 'X' || ch == 27) { // 退出
                m_isRunning = false;
            }
            break;
        default: break;
    }
    
    // 处理完功能键后清空，防止单次按键在多帧触发
    m_pInput->ClearFuncKey();
}

void GameLoop::Update() {
    // 获取当前方向并移动蛇（包含穿墙逻辑）
    Direction currentDir = m_pInput->GetLastLegalDirection();
    m_pSnake->Move(currentDir);
    
    // 更新陷阱移动
    m_pLevel->UpdateSpikes();
    
    Point head = m_pSnake->GetBody().front();
    
    // 吃到食物
    if (head == m_pFood->GetPos()) {
        m_pSnake->Grow(); 
        m_pFood->Generate(m_pSnake->GetBody());
        m_pLevel->AddScore(10); 
        m_pTimer->UpdateInterval(m_pLevel->GetLevel()); // 根据等级加速
    }
    
    // 碰撞检测：自撞 或 撞击动态尖刺
    bool hitSpike = false;
    for (const auto& s : m_pLevel->GetSpikes()) {
        if (head == s.pos) { hitSpike = true; break; }
    }

    if (m_pSnake->CheckSelfCollision() || hitSpike) {
        m_pState->SetState(GameState::GAME_OVER);
        if (m_pLevel->CheckNewRecord()) {
            SaveSystem::SaveTopScore(m_pLevel->GetTopScore());
        }
    }
}

void GameLoop::Render() {
    m_pRenderer->ClearBuffer();
    
    // 绘制 UI、边框、规则说明
    m_pRenderer->DrawUIFrame(m_pLevel->GetScore(), m_pLevel->GetLevel(), m_pLevel->GetTopScore(), m_pState->GetCurrentState());
    
    // 即时方向反馈显示（在 UI 区显示）
    int uiX = STAGE_WIDTH * 2 + 6;
    Direction d = m_pInput->GetLastLegalDirection();
    std::wstring dirStr = L"指令响应: ";
    if (d == Direction::UP) dirStr += L"↑ (W)";
    else if (d == Direction::DOWN) dirStr += L"↓ (S)";
    else if (d == Direction::LEFT) dirStr += L"← (A)";
    else if (d == Direction::RIGHT) dirStr += L"→ (D)";
    m_pRenderer->DrawTextW(uiX, 20, dirStr, COL_HIGHLIGHT);

    // 绘制游戏元素
    if (!m_pState->IsInState(GameState::MENU)) {
        // 绘制食物
        m_pRenderer->DrawPoint(m_pFood->GetPos().x, m_pFood->GetPos().y, L'★', COL_FOOD);
        
        // 绘制移动尖刺
        for(const auto& s : m_pLevel->GetSpikes()) {
            m_pRenderer->DrawPoint(s.pos.x, s.pos.y, L'▲', COL_SPIKE);
        }

        // 绘制蛇
        const auto& body = m_pSnake->GetBody();
        for (size_t i = 0; i < body.size(); i++) {
            wchar_t symbol = (i == 0) ? L'●' : L'○';
            WORD color = (i == 0) ? COL_SNAKE_HEAD : COL_SNAKE_BODY;
            m_pRenderer->DrawPoint(body[i].x, body[i].y, symbol, color);
        }
    }
    
    m_pRenderer->Present();
}