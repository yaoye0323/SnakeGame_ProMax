#include "include/GameLoop.h"
#include <ctime>
#include <cstdlib>

int main() {
    // 初始化随机数种子
    srand(static_cast<unsigned int>(time(nullptr)));
    
    GameLoop game;
    game.Run();
    
    return 0;
}