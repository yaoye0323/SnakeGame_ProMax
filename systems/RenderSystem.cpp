#include "../include/RenderSystem.h"
#include <iostream>
#include <string>

RenderSystem::RenderSystem() {
    m_hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    m_hBuffer = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    SetConsoleActiveScreenBuffer(m_hBuffer);
    
    // 布局：地图 (STAGE_WIDTH*2) + UI区域 (35)
    m_bufferSize = { (short)(STAGE_WIDTH * 2 + 35), (short)(STAGE_HEIGHT + 4) };
    m_screenBuffer = new CHAR_INFO[m_bufferSize.X * m_bufferSize.Y];
    
    CONSOLE_CURSOR_INFO ci = {1, FALSE}; 
    SetConsoleCursorInfo(m_hBuffer, &ci);
}

RenderSystem::~RenderSystem() { 
    SetConsoleActiveScreenBuffer(m_hOutput);
    delete[] m_screenBuffer; 
    CloseHandle(m_hBuffer); 
}

void RenderSystem::ClearBuffer() {
    for (int i = 0; i < m_bufferSize.X * m_bufferSize.Y; i++) {
        m_screenBuffer[i].Char.UnicodeChar = L' '; 
        m_screenBuffer[i].Attributes = 0;
    }
}

void RenderSystem::DrawPoint(int x, int y, wchar_t ch, WORD color) {
    if (x >= -1 && x <= STAGE_WIDTH && y >= -1 && y <= STAGE_HEIGHT) {
        int rx = (x + 1) * 2; 
        int ry = y + 1;       
        int idx1 = ry * m_bufferSize.X + rx; 
        int idx2 = idx1 + 1;
        
        if (idx1 >= 0 && idx2 < m_bufferSize.X * m_bufferSize.Y) {
            m_screenBuffer[idx1].Char.UnicodeChar = ch; 
            m_screenBuffer[idx1].Attributes = color;
            m_screenBuffer[idx2].Char.UnicodeChar = L' '; 
            m_screenBuffer[idx2].Attributes = color;
        }
    }
}

void RenderSystem::DrawTextW(int x, int y, const std::wstring& text, WORD color) {
    for (size_t i = 0; i < text.length(); i++) {
        int idx = y * m_bufferSize.X + (x + (int)i);
        if (idx >= 0 && idx < m_bufferSize.X * m_bufferSize.Y) {
            m_screenBuffer[idx].Char.UnicodeChar = text[i]; 
            m_screenBuffer[idx].Attributes = color;
        }
    }
}

void RenderSystem::DrawUIFrame(int score, int level, int topScore, GameState state) {
    // 绘制黄色空心方块墙壁
    for (int x = -1; x <= STAGE_WIDTH; x++) { 
        DrawPoint(x, -1, L'□', COL_WALL); 
        DrawPoint(x, STAGE_HEIGHT, L'□', COL_WALL); 
    }
    for (int y = -1; y <= STAGE_HEIGHT; y++) { 
        DrawPoint(-1, y, L'□', COL_WALL); 
        DrawPoint(STAGE_WIDTH, y, L'□', COL_WALL); 
    }
    
    int uiX = STAGE_WIDTH * 2 + 6;
    DrawTextW(uiX, 2, L"■ 游戏说明：", COL_TEXT);
    DrawTextW(uiX + 4, 3, L"A. 蛇身自撞，游戏结束", COL_TEXT);
    DrawTextW(uiX + 4, 4, L"B. 蛇可穿墙", COL_TEXT);
    DrawTextW(uiX + 4, 5, L"C. ≥50分出现致命尖刺(▲)", COL_SPIKE);
    
    DrawTextW(uiX, 7, L"■ 操作说明：", COL_TEXT);
    DrawTextW(uiX + 4, 8, L"移动: W/A/S/D 或 方向键", COL_TEXT);
    DrawTextW(uiX + 4, 9, L"存读档: S键 / L键", COL_TEXT);
    DrawTextW(uiX + 4, 10, L"暂停: P键 | 退出: X键", COL_TEXT);

    DrawTextW(uiX, 13, L"★ 最高纪录: " + std::to_wstring(topScore), COL_FOOD);
    DrawTextW(uiX, 14, L"☆ 当前难度: " + std::to_wstring(level) + L" 级", COL_TEXT);
    DrawTextW(uiX, 16, L"● 当前积分: " + std::to_wstring(score), COL_FOOD);

    if (state == GameState::MENU) {
        DrawTextW(STAGE_WIDTH - 6, STAGE_HEIGHT / 2, L"PRESS ANY KEY TO START", COL_WALL);
    } else if (state == GameState::PAUSED) {
        DrawTextW(STAGE_WIDTH - 2, STAGE_HEIGHT / 2, L"PAUSED", COL_WALL);
    } else if (state == GameState::GAME_OVER) {
        for(int i = 0; i < m_bufferSize.X * m_bufferSize.Y; i++) m_screenBuffer[i].Attributes = BG_GAMEOVER;
        DrawTextW(STAGE_WIDTH - 3, STAGE_HEIGHT / 2 - 1, L"GAME OVER!", COL_TEXT);
        DrawTextW(STAGE_WIDTH - 6, STAGE_HEIGHT / 2 + 1, L"R 重新开始 | X 退出", COL_TEXT);
    }
}

void RenderSystem::Present() {
    COORD pos = {0, 0}; 
    SMALL_RECT rect = {0, 0, (short)(m_bufferSize.X - 1), (short)(m_bufferSize.Y - 1)};
    WriteConsoleOutputW(m_hBuffer, m_screenBuffer, m_bufferSize, pos, &rect);
}