#pragma once
#include <QPointF>
#include <vector>


struct Bullet 
{
    QPointF bulletPosition;
    QPointF velocity;
    bool bulletHit = false; // checks weather a bullet hit an enemy i will use it on collisions
    int bulletRadius = 3;
    int bulletDamage = 1;
};