#include "player.hpp"
#include "bullet.hpp"
#include "enemy.hpp"
#include "gameManager.hpp"
#include "explosion.hpp"
#include "game.hpp"
#include <cmath>
#include <QtMath>
#include <algorithm>
#include <QRandomGenerator>
#include <QRectF>

void Game::SetArenaSize(QSizeF newSize)
{
    arenaSize = newSize;
}

void Game::SetGameState(GameState state)
{
    gameInstance.gameState = state;
}

const Player& Game::GetPlayer() const 
{
    return player;
}

const std::vector<Enemy>& Game::GetEnemies() const 
{ 
    return enemies;
}

const std::vector<Bullet>& Game::GetBullets() const 
{ 
    return bullets;
}

const std::vector<Explosion>& Game::GetExplosions() const 
{ 
    return explosions; 
}

const GameManager& Game::GetState() const 
{ 
    return gameInstance; 
}

bool Game::IsWaveOn() const
{
    return waveOn;
}


void Game::MoveBullets(float deltaTime)
    {
        for(Bullet& bullet : bullets)
    {
        bullet.bulletPosition += bullet.velocity * deltaTime;
    }
    }

void Game::RemoveBullets() 
    {
        bullets.erase(
              std::remove_if(bullets.begin(), bullets.end(), [this](Bullet& b) {
                return (!QRectF(QPointF(0, 0), arenaSize).contains(b.bulletPosition) || (b.bulletHit));
              }), bullets.end()
        );
    }

void Game::SpawnOneEnemy()
    {
            int side = QRandomGenerator::global()->bounded(4);
            QPointF spawnPos;
            switch (side)
            {
                case 0:  
                {
                    double spawnX = QRandomGenerator::global()->bounded(arenaSize.width());
                    spawnPos = QPointF(spawnX, 0.0);
                    break;
                }
                case 1:  
                {
                    double spawnY = QRandomGenerator::global()->bounded(arenaSize.height());
                    spawnPos = QPointF(arenaSize.width(), spawnY);
                    break;
                }
                case 2:  
                {
                    double spawnX = QRandomGenerator::global()->bounded(arenaSize.width());
                    spawnPos = QPointF(spawnX, arenaSize.height());
                    break;
                }
                case 3:  
                {
                    double spawnY = QRandomGenerator::global()->bounded(arenaSize.height());
                    spawnPos = QPointF(0.0, spawnY);
                    break;
                }
            }
            Enemy newEnemy {spawnPos};
            enemies.push_back(newEnemy);
    }

void Game::SpawnHorde(int count)
    {
        for (int i = 0; i < count; i++)
            SpawnOneEnemy();
    }

void Game::MoveEnemies(float deltaTime)
    {
        /*Now enemies collides with each other laters ill do a small radius check  each enemy we neighbors so no same position between 2 enemies*/
        for(Enemy& e : enemies)
        {
            QPointF dir = player.GetPosition() - e.enemyPosition;
            double dirLength = std::sqrt(dir.x() * dir.x() + dir.y() * dir.y());

            dir = (dirLength > 0.0) ? (dir/dirLength) : QPointF(0.0, 0.0);

            if (dirLength > e.attackRange) e.enemyPosition += dir * e.enemySpeed * deltaTime;
            else 
            {
                // attack TO IMPROVE
                if (e.enemyAttackCooldown <= 0.0f && !player.IsInvincible())
                {
                player.TakeDamage(e.enemyDamage);
                e.enemyAttackCooldown = 1.0f;
                player.IFrame(true);
                player.iFrameCooldown = 1.0f;
                if (player.IsDead())
                {
                    gameInstance.gameState = GameState::GameOver; // death
                }}

                if (e.enemyAttackCooldown > 0.0f)
                {
                   e.enemyAttackCooldown -= deltaTime;
                }
            }
        }
    }

void Game::SeparateEnemies()
    {
        if (enemies.empty()) return;

        const double cellSize = 2.0 * enemies.front().enemyRadius;
        const int cols = static_cast<int>(arenaSize.width() / cellSize) + 1;
        const int rows = static_cast<int>(arenaSize.height() / cellSize) + 1;

        if (enemyGrid.size() != static_cast<size_t>(cols * rows)) enemyGrid.resize(cols * rows);
        for (std::vector<int>& cell : enemyGrid) cell.clear();

        for (int i = 0; i < static_cast<int>(enemies.size()); i++)
        {
            int cx = std::clamp(static_cast<int>(enemies[i].enemyPosition.x() / cellSize), 0, cols - 1);
            int cy = std::clamp(static_cast<int>(enemies[i].enemyPosition.y() / cellSize), 0, rows - 1);
            enemyGrid[cy * cols + cx].push_back(i);
        }

        for (int i = 0; i < static_cast<int>(enemies.size()); i++)
        {
            Enemy& a = enemies[i];
            int cx = std::clamp(static_cast<int>(a.enemyPosition.x() / cellSize), 0, cols - 1);
            int cy = std::clamp(static_cast<int>(a.enemyPosition.y() / cellSize), 0, rows - 1);

            for (int oy = -1; oy <= 1; oy++)
            {
                for (int ox = -1; ox <= 1; ox++)
                {
                    int nx = cx + ox;
                    int ny = cy + oy;
                    if (nx < 0 || ny < 0 || nx >= cols || ny >= rows) continue;

                    for (int j : enemyGrid[ny * cols + nx])
                    {
                        if (j <= i) continue;

                        Enemy& b = enemies[j];
                        double minDist = a.enemyRadius + b.enemyRadius + 10;
                        QPointF diff = a.enemyPosition - b.enemyPosition;
                        double distSq = diff.x() * diff.x() + diff.y() * diff.y();
                        if (distSq >= minDist * minDist) continue;

                        double dist = std::sqrt(distSq);
                        QPointF dir = (dist > 0.0) ? (diff / dist) : QPointF(1.0, 0.0);
                        QPointF push = dir * ((minDist - dist) * 0.5);
                        a.enemyPosition += push;
                        b.enemyPosition -= push;
                    }
                }
            }
        }
    }

void Game::RemoveEnemies() 
    {
        enemies.erase(
            std::remove_if(enemies.begin(), enemies.end(), [] (Enemy& e){
            return (e.enemyHealth <= 0);
            }), enemies.end()
        );
    }

void Game::EnemyHitCheck()
    {
        for (Enemy& e : enemies)
        {
            for (Bullet& b: bullets)
            {
                if (b.bulletHit) continue; // prevent 1 bullet hitting multiple enemies in a single frame
                QPointF distance = e.enemyPosition - b.bulletPosition;
                double length = std::sqrt(distance.x() * distance.x() + distance.y() * distance.y());

                if (length < (b.bulletRadius + e.enemyRadius)) 
                {
                    e.enemyHealth -= b.bulletDamage;
                    b.bulletHit = true;
                    if (e.enemyHealth <= 0) 
                    {
                        gameInstance.playerScore += std::max(1, gameInstance.wave) * e.enemyScore;
                        explosions.push_back(Explosion{e.enemyPosition});
                        break;
                    }
                }
            }
        } 
    }

void Game::UpdateWave() 
    {
        if(enemies.empty())
        {
            gameInstance.wave ++;
            SpawnHorde(std::min(gameInstance.wave * 100, 3000));
        }
    }

void Game::UpdateExplosions(float deltaTime)
    {
        for (Explosion& ex : explosions)
        {
            ex.timer += deltaTime;
        }

        explosions.erase(
            std::remove_if(explosions.begin(), explosions.end(), [](Explosion& ex)
        {
            return (ex.timer >= ex.duration);
        }), explosions.end()
        );
    }

void Game::Reset()
    {
        enemies.clear();
        bullets.clear();
        explosions.clear();
        player = Player();
        gameInstance.wave = 0;
        gameInstance.playerScore = 0;
        gameInstance.gameState = GameState::Playing;
    }

void Game::Update(float deltaTime, const InputState& input)
{
    if (gameInstance.gameState != GameState::Playing) return;
        player.GetGun().Update(deltaTime);
        player.Move(input.moveDir.x(), input.moveDir.y(), deltaTime);
        player.GetGun().AimAt(player.GetPosition(), input.aimTarget);
        Shoot(input.firing);
        MoveBullets(deltaTime);
        //SpawnOneEnemy(deltaTime);
        if (waveOn)  UpdateWave();
        MoveEnemies(deltaTime);
        SeparateEnemies();
        player.IFrameCooldownUpdate(deltaTime);
        EnemyHitCheck();
        RemoveBullets();
        RemoveEnemies();
        UpdateExplosions(deltaTime);
}

void Game::Shoot(bool firing)
{
    if (firing && player.GetGun().Shoot())
    {
        double rotCos = std::cos(qDegreesToRadians(player.GetGun().GetRotation()));
        double rotSin = std::sin(qDegreesToRadians(player.GetGun().GetRotation()));
        Bullet newBullet {player.GetPosition(), QPointF(rotCos * player.GetGun().GetBulletSpeed(), rotSin * player.GetGun().GetBulletSpeed())};
        bullets.push_back(newBullet);
    }
}

void Game::SpawnEnemyAt(QPointF position)
{
    enemies.push_back(Enemy {position});
}

void Game::SpawnBulletAt(QPointF position)
{
    bullets.push_back(Bullet {position});
}

void Game::SetWave(bool value)
{
   waveOn = value;
}