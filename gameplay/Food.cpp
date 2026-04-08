#include "../include/Food.h"
#include <cstdlib>

Food::Food() { m_pos = {5, 5}; }

void Food::Generate(const std::deque<Point>& snakeBody) {
    bool collision;
    do {
        collision = false; 
        m_pos.x = rand() % STAGE_WIDTH; 
        m_pos.y = rand() % STAGE_HEIGHT;
        
        for (const auto& p : snakeBody) {
            if (p == m_pos) { collision = true; break; }
        }
    } while (collision);
}

Point Food::GetPos() const { return m_pos; }
void Food::SetPos(Point p) { m_pos = p; }