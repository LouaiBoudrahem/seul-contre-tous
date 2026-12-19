#pragma once
#include <QPointF>


class Gun
{
   public:
  
    bool Shoot();
    float GetFireRate() const;
    int GetAmmoCount() const;
    double GetRotation() const;
    double AimAt(QPointF from, QPointF to);
    void Reload();
    void Update(float deltaTime);
    float GetBulletSpeed() const;

    private:

    int ammoCount = 100;  //TO DO LATER
    float fireRate = 10.0f; // shots per second
    int maxAmmo = 100; // TO DO LATER
    double rotation = 0.0;
    float cooldownTimer = 0.0f;
    float reloadTime = 2.0f;
    float bulletSpeed = 600.0f; 

};
