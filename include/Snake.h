#ifndef SNAKE_H
#define SNAKE_H
#include "Common.h"

class Snake {
public:
    Snake();
    void Move(Direction dir);
    void Grow();
    bool CheckSelfCollision() const;
    void Reset();
    
    const std::deque<Point>& GetBody() const;
    void SetBody(const std::deque<Point>& newBody);

private:
    std::deque<Point> m_body;
};

#endif