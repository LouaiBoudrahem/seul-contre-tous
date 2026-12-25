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
#include "game.hpp"
#include <cmath>
#include <QtMath>
#include <algorithm>
#include <QRandomGenerator>
#include <QColor>
#include <QPixmap>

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
       game.SetArenaSize(size());
       if (game.GetState().gameState != GameState::Playing) return;
       float deltaTime = clock.restart() / 1000.0f;
       lastDeltaTime = deltaTime;
       InputState input;
       input.moveDir = CarMovement();
       input.aimTarget = mousePosition;
       input.firing = bmousePressed;
       game.Update(deltaTime, input);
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
            game.SpawnHorde(2000);
        }
        if(event->key() == Qt::Key_R)
        {
            game.Reset();
            clock.restart(); // can reset anytime now...later only after gameOver && gameInstance.gameState == GameState::Menu;
            game.SpawnHorde(menuEnemyCount);
        }
        if((event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && game.GetState().gameState == GameState::Menu)
        {
            game.Reset();
            clock.restart();
            game.SpawnHorde(menuEnemyCount);
        }
        if(event->key() == Qt::Key_U)
        {
            game.SetWave(!game.IsWaveOn());
        }
        if((event->key() == Qt::Key_Escape) && ((game.GetState().gameState == GameState::Menu) ||(game.GetState().gameState == GameState::GameOver)))
        {
            QApplication::quit();
        }
        if (game.GetState().gameState == GameState::Menu)
        {
           if (event->key() == Qt::Key_Up)   menuEnemyCount += 100;
           if (event->key() == Qt::Key_Down) menuEnemyCount -= 100;
           menuEnemyCount = std::clamp(menuEnemyCount, 10, 5000);
        }
        if((event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && game.GetState().gameState == GameState::GameOver)
        {
            game.SetGameState(GameState::Menu);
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

    QPointF CarMovement() {

        QPointF direction(0.0, 0.0);

        if(bWPressed) direction.ry() += -1.0;

        if(bSPressed) direction.ry() += 1.0;

        if(bAPressed) direction.rx() += -1.0;

        if(bDPressed) direction.rx() += 1.0;

        return direction;
    }


    void paintEvent(QPaintEvent* event) override 
    {
      QPainter painter(this);
      const Player& player = game.GetPlayer();
      const GameManager& state = game.GetState();

      switch (state.gameState)
      {
        case GameState::Menu : 
        {
           painter.drawPixmap(rect(), menuImage);
           QFont font = painter.font();
           font.setPointSize(48);          
           font.setBold(true);
           painter.setFont(font);
           painter.drawText(QRect(0, height()/2 - 80, width(), 80), Qt::AlignCenter, "SEUL CONTRE TOUS");

           font.setPointSize(16);        
           font.setBold(false);
           painter.setFont(font);
           painter.drawText(QRect(0, height()/2 + 10, width(), 40), Qt::AlignCenter, "Press ENTER to start");
           painter.setFont(QFont("Arial", 14));
           int y = height() / 2 + 10;

           painter.drawText(QRect(0, y + 40,       width(), 30), Qt::AlignCenter, "Enemies: " + QString::number(menuEnemyCount) + "   (UP / DOWN to change)");
           painter.drawText(QRect(0, y + 80,  width(), 30), Qt::AlignCenter, "ZQSD: move    Mouse: aim    Left click: fire");
           painter.drawText(QRect(0, y + 100,  width(), 30), Qt::AlignCenter, "ENTER: start    ESC: quit");
           break;
        }
        case GameState::Playing :
        {
            /*painter.setBrush(Qt::blue);
            painter.setPen(Qt::black);
            painter.drawRect(player.GetPosition().x() - 20, player.GetPosition().y() - 10, 40, 20);  
            painter.save();
            painter.translate(player.GetPosition().x(), player.GetPosition().y());
            painter.rotate(player.GetGun().GetRotation());
            painter.setBrush(Qt::black);
            painter.drawRect(0, -3, 30, 6);
            painter.restore();*/

            painter.drawPixmap(rect(), groundImage);

            painter.drawPixmap(player.GetPosition() - QPointF(carImage.width() / 2.0, carImage.height() / 2.0), carImage);

            painter.save();
            painter.translate(player.GetPosition().x(), player.GetPosition().y());
            painter.rotate(player.GetGun().GetRotation());
            painter.drawPixmap(0, -gunImage.height() / 2, gunImage);
            painter.restore();

            for(const Bullet& bullet : game.GetBullets())
            {
              painter.drawEllipse(bullet.bulletPosition, bullet.bulletRadius, bullet.bulletRadius);
            }

            //painter.setBrush(Qt::red);
            //painter.setPen(Qt::NoPen);
            for(const Enemy& enemy : game.GetEnemies())
            {
                  //painter.drawRect(enemy.enemyPosition.x() - 10, enemy.enemyPosition.y() - 10, 20, 20);
                  painter.drawPixmap(enemy.enemyPosition.x() - 10, enemy.enemyPosition.y() - 10, 20, 20, enemyImage);
            }

            for (const Explosion& e : game.GetExplosions())
            {
                float t = e.timer / e.duration;           
                int alpha = static_cast<int>(255 * (1.0f - t));  
                painter.setBrush(QColor(255, 150, 0, alpha));   
                float radius = t * e.maxRadius;                  
                //painter.drawEllipse(e.position, radius, radius);

                painter.setOpacity(1.0f - t);
                painter.drawPixmap(QRectF(e.position.x() - radius, e.position.y() - radius, radius * 2, radius * 2), explosionImage, explosionImage.rect());
            }

            painter.setOpacity(1.0);

            painter.setBrush(Qt::gray);
            painter.drawRect(QRectF(width() - barWidth - 10, 10, barWidth, 20));
            float sliderValue = (static_cast<float>(player.GetPlayerHealth()))/player.GetPlayerMaxHealth();
            painter.setBrush(Qt::green);
            painter.drawRect(QRectF(width() - barWidth - 10, 10, sliderValue * barWidth, 20));
            painter.setPen(Qt::black);
            painter.drawText(10, 20, "FPS: " + QString::number((1.0f)/lastDeltaTime));
            painter.drawText(10, 40, "Enemies count: " + QString::number(game.GetEnemies().size()));
            painter.drawText(10, 60, "Wave :" + QString::number(state.wave));
            painter.drawText(10, 80, "Player Score :" + QString::number(state.playerScore));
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

    Game game;

    QElapsedTimer clock;
    const float barWidth = 200.0f;
    float lastDeltaTime = 0.0f;
    int menuEnemyCount = 100;

    // images var

    QPixmap carImage = QPixmap(":/images/car.png").scaled(40, 20, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap gunImage = QPixmap(":/images/gun.png").scaled(30, 30, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap enemyImage = QPixmap(":/images/enemy2.png").scaled(40, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap explosionImage = QPixmap(":/images/explosion.png").scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap groundImage = QPixmap(":/images/ground.png").scaled(1280, 720, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap menuImage = QPixmap(":/images/menu.png").scaled(1280, 720, Qt::KeepAspectRatio, Qt::SmoothTransformation);
 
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