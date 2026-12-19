#pragma once
#include <QPointF>


struct Explosion 
{
    QPointF position;
    float timer = 0.0f;
    float duration = 0.4f;
    float maxRadius = 20.0f;
};