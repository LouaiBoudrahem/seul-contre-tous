#pragma once
#include <QPointF>
#include "gun.hpp"

class Player 
{
    public:

    void Move(double deltaX, double deltaY, float deltaTime);
    QPointF GetPosition() const;
    Gun& GetGun();
    const Gun& GetGun() const;

    void TakeDamage(int damage);
    bool IsDead() const;

    int GetPlayerHealth() const;
    int GetPlayerMaxHealth() const;


    bool IsInvincible() const;
    void IFrame(bool iframe);
    void IFrameCooldownUpdate(float deltaTime);
    float iFrameCooldown = 0.0f;


    private:

    QPointF playerPosition = {640.0f, 360.0f};
    int playerHealth = 100;
    float playerMoveSpeed = 300.0f;
    Gun playerGun;
    int playerMaxHealth = 100;
    bool iFrameON = false;

};