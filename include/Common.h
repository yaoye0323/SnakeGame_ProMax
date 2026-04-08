#ifndef COMMON_H
#define COMMON_H

#include <windows.h>
#include <vector>
#include <deque>
#include <string>

// 逻辑网格尺寸
const int STAGE_WIDTH = 25;
const int STAGE_HEIGHT = 25;
const int MAX_SNAKE_LEN = 625;

// 控制台颜色定义
const WORD COL_SNAKE_HEAD = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD COL_SNAKE_BODY = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const WORD COL_FOOD = FOREGROUND_RED | FOREGROUND_INTENSITY;
const WORD COL_WALL = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const WORD COL_SPIKE = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD COL_TEXT = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD COL_HIGHLIGHT = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY; // 新增：青色高亮
const WORD BG_GAMEOVER = BACKGROUND_RED | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

enum class GameState { MENU, RUNNING, PAUSED, GAME_OVER, EXIT };
enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

struct Point {
    int x, y;
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
    bool operator!=(const Point& other) const { return !(*this == other); }
};

struct Spike {
    Point pos;
    int dir; 
};

struct GameSaveData {
    Point snakeBody[MAX_SNAKE_LEN];
    int bodySize;
    Direction currentDir;
    Point foodPos;
    int currentScore;
    int currentLevel;
};

#endif