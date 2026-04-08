#ifndef FOOD_H
#define FOOD_H
#include "Common.h"

class Food {
public:
    Food();
    void Generate(const std::deque<Point>& snakeBody);
    Point GetPos() const;
    void SetPos(Point p);

private:
    Point m_pos;
};

#endif