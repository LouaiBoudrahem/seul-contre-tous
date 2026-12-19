#pragma once

enum class GameState {Menu, Playing, GameOver};

struct GameManager 
{
   // bool bGameOver = false;
   GameState gameState = GameState::Menu;
    int playerScore = 0;
    int wave = 0;
};