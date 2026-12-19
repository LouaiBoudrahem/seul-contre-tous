#pragma once
#include <QPointF>


struct Enemy {
    QPointF enemyPosition;
    float enemySpeed = 100.0f;
    int enemyHealth = 1;
    int enemyDamage =10;
    int enemyRadius = 10;
    double attackRange = 30.0;
    int enemyScore = 10;
    float enemyAttackCooldown = 0.0f;
};