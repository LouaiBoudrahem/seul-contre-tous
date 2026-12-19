#include <QApplication>
#include <QWidget>
#include <QTimer>
#include <iostream>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QDebug>
#include <QElapsedTimer>
#include <QPainter>
#include "player.hpp"
#include "bullet.hpp"
#include "enemy.hpp"
#include "gameManager.hpp"
#include "explosion.hpp"
#include <cmath>
#include <QtMath>
#include <algorithm>
#include <QRandomGenerator>
#include <QColor>

class GameView : public QWidget 
{
    public:

    GameView()

    {
       connect(&timer, &QTimer::timeout, this, &GameView::tick);
       timer.start(16); 
       setMouseTracking(true);
       clock.start();
    }

    private:

    void tick() {

        update();
        if (gameInstance.gameState != GameState::Playing) return;
        frame++;
        float deltaTime = clock.restart() / 1000.0f; 
        lastDeltaTime = deltaTime;
        player.GetGun().Update(deltaTime);

        //qDebug() << "Frame: " << frame; //frame rates print TO DELETE LATER
        CarMovement(deltaTime);
        player.GetGun().AimAt(player.GetPosition(), mousePosition);
        Shoot();
        MoveBullets(deltaTime);
        //SpawnOneEnemy(deltaTime);
        UpdateWave();
        MoveEnemies(deltaTime);
        SeparateEnemies();
        player.IFrameCooldownUpdate(deltaTime);
        EnemyHitCheck();
        RemoveBullets();
        RemoveEnemies();
        UpdateExplosions(deltaTime);
    }

    void keyPressEvent(QKeyEvent* event) override {

        if(event->isAutoRepeat()) {    // ignore auto-repeat events removes stuttering when holding down a key (aaaaaa gives fake release events so messes up my boolean logic)
            return;
        }

        if(event-> key() == Qt::Key_A || event-> key() == Qt::Key_Left) {
           bAPressed = true;
        }

        if(event->key() == Qt::Key_D || event-> key() == Qt::Key_Right) {
           bDPressed = true;
        }

        if(event->key() == Qt::Key_W || event-> key() == Qt::Key_Up) {
           bWPressed = true;
        }

        if(event->key() == Qt::Key_S || event-> key() == Qt::Key_Down) {
           bSPressed = true;
        }
        if(event->key() == Qt::Key_P)
        {
            SpawnHorde(2000);
        }
        if(event->key() == Qt::Key_R)
        {
            ResetGame(); // can reset anytime now...later only after gameOver && gameInstance.gameState == GameState::Menu;
        }
        if((event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && gameInstance.gameState == GameState::Menu)
        {
            ResetGame();
        }
    }

    void mouseMoveEvent(QMouseEvent* event) override 
    { 
        
        mousePosition = event->position();
    }

    void mousePressEvent(QMouseEvent* event) override {

      if(event->button() == Qt::LeftButton) {

        bmousePressed = true;

      }
    }

    void mouseReleaseEvent(QMouseEvent* event) override {

        if(event->button() == Qt::LeftButton) {
        
         bmousePressed = false;
        
      }
    }

    void keyReleaseEvent(QKeyEvent* event) override {

        if(event->isAutoRepeat()) {
            return;
        }

        if(event->key() == Qt::Key_A || event-> key() == Qt::Key_Left) {
            bAPressed = false;
        }

        if(event->key() == Qt::Key_D || event-> key() == Qt::Key_Right) {
            bDPressed = false;
        }

        if(event->key() == Qt::Key_W || event-> key() == Qt::Key_Up) {
            bWPressed = false;
        }

        if(event->key() == Qt::Key_S || event-> key() == Qt::Key_Down) {
            bSPressed = false;
        }
    }

    void CarMovement(float deltaTime) {

        QPointF direction(0.0, 0.0);

        if(bWPressed) direction.ry() += -1.0;

        if(bSPressed) direction.ry() += 1.0;

        if(bAPressed) direction.rx() += -1.0;

        if(bDPressed) direction.rx() += 1.0;

        player.Move(direction.x(), direction.y(), deltaTime);
    }

    void Shoot()
    {
       if(bmousePressed && player.GetGun().Shoot()) 
       {
            double rotCos = std::cos(qDegreesToRadians(player.GetGun().GetRotation()));
            double rotSin = std::sin(qDegreesToRadians(player.GetGun().GetRotation()));
            Bullet newBullet {player.GetPosition(), QPointF(rotCos * player.GetGun().GetBulletSpeed(), rotSin * player.GetGun().GetBulletSpeed())};
            bullets.push_back(newBullet);
       }

    }

    void MoveBullets(float deltaTime)
    {
        for(Bullet& bullet : bullets)
    {
        bullet.bulletPosition += bullet.velocity * deltaTime;
    }
    }

    void RemoveBullets() 
    {
        bullets.erase(
              std::remove_if(bullets.begin(), bullets.end(), [this](Bullet& b) {
                return (!rect().contains(b.bulletPosition.toPoint()) || (b.bulletHit));
              }), bullets.end()
        );
    }

    void SpawnEnemies(float deltaTime)
    {
        if (spawnTimer <= 0.0f) 
        {
            SpawnOneEnemy();
            spawnTimer = 1.0f;
        } else spawnTimer -= deltaTime;
    }

    void SpawnOneEnemy()
    {
            int side = QRandomGenerator::global()->bounded(4);
            QPointF spawnPos;
            switch (side)
            {
                case 0:  
                {
                    double spawnX = QRandomGenerator::global()->bounded(width());
                    spawnPos = QPointF(spawnX, 0.0);
                    break;
                }
                case 1:  
                {
                    double spawnY = QRandomGenerator::global()->bounded(height());
                    spawnPos = QPointF(width(), spawnY);
                    break;
                }
                case 2:  
                {
                    double spawnX = QRandomGenerator::global()->bounded(width());
                    spawnPos = QPointF(spawnX, height());
                    break;
                }
                case 3:  
                {
                    double spawnY = QRandomGenerator::global()->bounded(height());
                    spawnPos = QPointF(0.0, spawnY);
                    break;
                }
            }
            Enemy newEnemy {spawnPos};
            enemies.push_back(newEnemy);
    }

    void SpawnHorde(int count)
    {
        for (int i = 0; i < count; i++)
            SpawnOneEnemy();
    }

    void MoveEnemies(float deltaTime)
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

    void SeparateEnemies()
    {
        if (enemies.empty()) return;

        const double cellSize = 2.0 * enemies.front().enemyRadius;
        const int cols = static_cast<int>(width() / cellSize) + 1;
        const int rows = static_cast<int>(height() / cellSize) + 1;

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

    void RemoveEnemies() 
    {
        enemies.erase(
            std::remove_if(enemies.begin(), enemies.end(), [] (Enemy& e){
            return (e.enemyHealth <= 0);
            }), enemies.end()
        );
    }

    void EnemyHitCheck()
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
                        gameInstance.playerScore += gameInstance.wave * e.enemyScore;
                        explosions.push_back(Explosion{e.enemyPosition});
                        break;
                    }
                }
            }
        } 
    }

    void UpdateWave() 
    {
        if(enemies.empty())
        {
            gameInstance.wave ++;
            SpawnHorde(std::min(gameInstance.wave * 100, 3000));
        }
    }

    void UpdateExplosions(float deltaTime)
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

    void ResetGame()
    {
        enemies.clear();
        bullets.clear();
        explosions.clear();
        player = Player();
        gameInstance.wave = 0;
        gameInstance.playerScore = 0;
        gameInstance.gameState = GameState::Playing;
        clock.restart();
    }

    void paintEvent(QPaintEvent* event) override 
    {
      QPainter painter(this);

      switch (gameInstance.gameState)
      {
        case GameState::Menu : 
        {
           QFont font = painter.font();
           font.setPointSize(48);          
           font.setBold(true);
           painter.setFont(font);
           painter.drawText(QRect(0, height()/2 - 80, width(), 80), Qt::AlignCenter, "SEUL CONTRE TOUS");

           font.setPointSize(16);        
           font.setBold(false);
           painter.setFont(font);
           painter.drawText(QRect(0, height()/2 + 10, width(), 40), Qt::AlignCenter, "Press ENTER to start");
           break;
        }
        case GameState::Playing :
        {
            painter.setBrush(Qt::blue);
            painter.setPen(Qt::black);
            painter.drawRect(player.GetPosition().x() - 20, player.GetPosition().y() - 10, 40, 20);  
            painter.save();
            painter.translate(player.GetPosition().x(), player.GetPosition().y());
            painter.rotate(player.GetGun().GetRotation());
            painter.setBrush(Qt::black);
            painter.drawRect(0, -3, 30, 6);
            painter.restore();

            for(const Bullet& bullet : bullets)
            {
              painter.drawEllipse(bullet.bulletPosition, bullet.bulletRadius, bullet.bulletRadius);
            }

            painter.setBrush(Qt::red);
            painter.setPen(Qt::NoPen);
            for(const Enemy& enemy : enemies)
            {
                  painter.drawRect(enemy.enemyPosition.x() - 10, enemy.enemyPosition.y() - 10, 20, 20);
            }

            for (const Explosion& e : explosions)
            {
                float t = e.timer / e.duration;           
                int alpha = static_cast<int>(255 * (1.0f - t));  
                painter.setBrush(QColor(255, 150, 0, alpha));   
                float radius = t * e.maxRadius;                  
                painter.drawEllipse(e.position, radius, radius);
            }

            painter.setBrush(Qt::gray);
            painter.drawRect(QRectF(width() - barWidth - 10, 10, barWidth, 20));
            float sliderValue = (static_cast<float>(player.GetPlayerHealth()))/player.GetPlayerMaxHealth();
            painter.setBrush(Qt::green);
            painter.drawRect(QRectF(width() - barWidth - 10, 10, sliderValue * barWidth, 20));
            painter.setPen(Qt::black);
            painter.drawText(10, 20, "FPS: " + QString::number((1.0f)/lastDeltaTime));
            painter.drawText(10, 40, "Enemies count: " + QString::number(enemies.size()));
            painter.drawText(10, 60, "Wave :" + QString::number(gameInstance.wave));
            painter.drawText(10, 80, "Player Score :" + QString::number(gameInstance.playerScore));
            break;
  
        }
        case GameState::GameOver :
        {

            painter.drawText(rect(), Qt::AlignCenter, "GAME OVER");
            break;

        }

      }


      Q_UNUSED(event); //prevents warning, event is unused

    }

    QTimer timer;

    int frame = 0;
    //std::vector<float> mousePosition = {0.0f, 0.0f}; overkill
    //std::array<float, 2> mousePosition = {0.0f, 0.0f}; // overkill
    QPointF mousePosition = {0.0f, 0.0f};
    bool bmousePressed = false;
    bool bWPressed = false;
    bool bSPressed = false;
    bool bAPressed = false;
    bool bDPressed = false;

    QElapsedTimer clock;
    GameManager gameInstance;
    Player player;
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    std::vector<Explosion> explosions;
    std::vector<std::vector<int>> enemyGrid;
    float spawnTimer = 1.0f;
    const float barWidth = 200.0f;
    float lastDeltaTime = 0.0f;
 
};



int main(int argc, char *argv[]) 
{
    QApplication app(argc, argv);
    GameView window;
    window.setWindowTitle("Seul Contre tous");
    window.resize(1280, 720);
    window.show();

    return app.exec();
}