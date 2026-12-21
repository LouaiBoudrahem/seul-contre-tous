#include <QtTest>
#include "player.hpp"
#include "game.hpp"


class TestGame : public QObject
{
    Q_OBJECT


private slots:
        void playerTakeDamageTest();
        void SpawnEnemyAtTest();
        void bulletHitsEnemyTest();
        void killRaisesScoreTest();
        void playerDiesGameOverTest();
        void EnemyNumCountTest_data();
        void EnemyNumCountTest();
};


void TestGame::playerTakeDamageTest()
{
    Player player;

    player.TakeDamage(30);

    QCOMPARE(player.GetPlayerHealth(), 70);
    QVERIFY(!player.IsDead());
}

void TestGame::SpawnEnemyAtTest()
{
    Game game;
    game.Reset();
    QPointF position {640.0, 360.0};
    game.SpawnEnemyAt(position);
    QCOMPARE(game.GetEnemies().size(), std::size_t{1});
    QCOMPARE(game.GetEnemies()[0].enemyPosition, position);
}

void TestGame::bulletHitsEnemyTest()
{
    Game game;
    game.Reset();
    game.SetWave(false);
    QPointF position {640.0, 300.0};
    game.SpawnEnemyAt(position);
    game.SpawnBulletAt(position);
    game.Update(0.016f, InputState{QPointF(0.0, 0.0), QPointF(0.0, 0.0), false});
    QCOMPARE(game.GetEnemies().size(), std::size_t{0});
    QCOMPARE(game.GetBullets().size(), std::size_t{0});
    QCOMPARE(game.GetExplosions().size(), std::size_t{1});


}

void TestGame::killRaisesScoreTest()
{
    Game game;
    game.Reset();
    game.SetWave(false);
    QPointF position {640.0, 300.0};
    game.SpawnEnemyAt(position);
    game.SpawnBulletAt(position);
    int curr_score = game.GetState().playerScore;
    int enemyScore = game.GetEnemies()[0].enemyScore;
    game.Update(0.016f, InputState{});
    QCOMPARE(game.GetEnemies().size(), std::size_t{0});
    QCOMPARE(game.GetBullets().size(), std::size_t{0});
    QCOMPARE(game.GetExplosions().size(), std::size_t{1});
    QCOMPARE(game.GetState().playerScore, curr_score + enemyScore);
}

void TestGame::playerDiesGameOverTest()
{
    Game game;
    game.Reset();
    game.SetWave(false);
    game.SpawnEnemyAt(game.GetPlayer().GetPosition());
    for (int i = 0; i <= 1000; i++) game.Update(0.016f, InputState{});
    QVERIFY(game.GetPlayer().IsDead());
    QCOMPARE(game.GetState().gameState, GameState::GameOver);
}

void TestGame::EnemyNumCountTest_data()
{
      QTest::addColumn<int>("count");
      QTest::newRow("small") << 10;
      QTest::newRow("medium") << 500;
      QTest::newRow("big") << 2000;
}

void TestGame::EnemyNumCountTest()
{
    QFETCH(int, count);
    Game game;
    game.Reset();
    game.SpawnHorde(count);
    QCOMPARE(game.GetEnemies().size(), static_cast<std::size_t>(count));
}

QTEST_APPLESS_MAIN(TestGame)
#include "test_game.moc" 
