#include "player.hpp"
#include <cmath>
#include <algorithm>


void Player::Move(double deltaX, double deltaY, float deltaTime)
{
    QPointF direction = QPointF(deltaX, deltaY);
    
    double length = std::sqrt(direction.x() * direction.x() + direction.y() * direction.y());
    direction = (length > 0.0) ? (direction / length) : QPointF(0.0f, 0.0f);

    playerPosition.setX(playerPosition.x() + direction.x() * playerMoveSpeed * deltaTime);
    playerPosition.setY(playerPosition.y() + direction.y() * playerMoveSpeed * deltaTime);    
}

QPointF Player::GetPosition() const 
{
    return playerPosition;
}

Gun& Player::GetGun()
{
    return playerGun;
}

const Gun& Player::GetGun() const
{
    return playerGun;
}

void Player::TakeDamage(int damage) 
{
    if(IsDead()) return;

    playerHealth = std::clamp(playerHealth - damage, 0, playerMaxHealth);
}

bool Player::IsDead() const
{
    return (playerHealth <= 0);
}

int Player::GetPlayerHealth() const
{
    return playerHealth;
}

int Player::GetPlayerMaxHealth() const
{
    return playerMaxHealth;
}

bool Player::IsInvincible() const
{
   return iFrameON;
}

void Player::IFrameCooldownUpdate(float deltaTime)
{
    if (iFrameCooldown > 0.0f) 
    {
        iFrameCooldown -= deltaTime;
    }else iFrameON = false;
}

void Player::IFrame(bool iframe)
{
    iFrameON = iframe;
}

