#pragma once
#include <vector>
#include <QPointF>
#include <QSizeF>
#include "player.hpp"
#include "bullet.hpp"
#include "enemy.hpp"
#include "explosion.hpp"
#include "gameManager.hpp"

struct InputState
{
    QPointF moveDir;
    QPointF aimTarget;
    bool firing = false;
};

class Game
{
public:
    void Update(float deltaTime, const InputState& input);
    void Reset();
    void SpawnHorde(int count);
    void SetArenaSize(QSizeF size);
    void SpawnEnemyAt(QPointF position);
    void SpawnBulletAt(QPointF position);
    void SetWave(bool value);
    void SetGameState(GameState state);

    const Player& GetPlayer() const;
    const std::vector<Enemy>& GetEnemies() const;
    const std::vector<Bullet>& GetBullets() const;
    const std::vector<Explosion>& GetExplosions() const;
    const GameManager& GetState() const;
    bool IsWaveOn() const;

private:
    void Shoot(bool firing);
    void MoveBullets(float deltaTime);
    void RemoveBullets();
    void SpawnOneEnemy();
    void MoveEnemies(float deltaTime);
    void SeparateEnemies();
    void EnemyHitCheck();
    void RemoveEnemies();
    void UpdateWave();
    void UpdateExplosions(float deltaTime);

    Player player;
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    std::vector<Explosion> explosions;
    std::vector<std::vector<int>> enemyGrid;
    GameManager gameInstance;
    QSizeF arenaSize {1280, 720};
    bool waveOn = false;
};