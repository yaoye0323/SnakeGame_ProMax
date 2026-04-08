#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H
#include "Common.h"
#include <string>

class RenderSystem {
public:
    RenderSystem();
    ~RenderSystem();
    
    void ClearBuffer();
    void DrawPoint(int x, int y, wchar_t ch, WORD color);
    void DrawTextW(int x, int y, const std::wstring& text, WORD color);
    void DrawUIFrame(int score, int level, int topScore, GameState state);
    void Present();

private:
    HANDLE m_hOutput;
    HANDLE m_hBuffer;
    CHAR_INFO* m_screenBuffer;
    COORD m_bufferSize;
};

#endif