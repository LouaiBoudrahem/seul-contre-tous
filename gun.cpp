#include "gun.hpp"
#include <cmath>
#include <QtMath>


bool Gun::Shoot() 
{
    if(cooldownTimer <= 0.0f /*&& ammoCount > 0*/) 
    {
        ammoCount--;
        cooldownTimer = 1.0f / fireRate;
        return true;

    } else return false;
}

float Gun::GetFireRate() const 
{
    return fireRate;
}

int Gun::GetAmmoCount() const 
{
    return ammoCount;
}

double Gun::GetRotation() const 
{
    return rotation;
}

double Gun::AimAt(QPointF from, QPointF to) 
{
    QPointF dir = to - from;
    double radiantAngle = std::atan2(dir.y(), dir.x()); // works in double not float, can give problem if using float , QPaintF.x() returns double
    rotation = qRadiansToDegrees(radiantAngle);
    return rotation;
}

void Gun::Reload()
{
    if(ammoCount < maxAmmo) 
    {
        ammoCount = maxAmmo;
        cooldownTimer = reloadTime;
    }
}

void Gun::Update(float deltaTime) 
{
    if(cooldownTimer > 0.0f)
    {
        cooldownTimer -= deltaTime;
    }
}

float Gun::GetBulletSpeed() const 
{
    return bulletSpeed;
}