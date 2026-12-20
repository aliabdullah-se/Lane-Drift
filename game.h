#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <time.h>

using namespace sf;
using namespace std;

// --- Function Declarations ---
void runApp();

int menu();
int newgame();
// Both gameplay functions return 1 when the result screen requests a replay.
int player1(bool, Sprite enemies[], const int ENEMY_COUNT = 4);
int player2(bool, Sprite enemies[], const int ENEMY_COUNT = 4);
int pause(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score = 0);
int maps();
int scorewindow();
void Loading();
void intro();
void sorter(int arr[5]);
int highscores(int cscore);
void speedupdater(Clock &speedupdater);
int loader(Sprite enemies[]);
void game_save(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score = 0);
void startCountdown();
int drawWinner(int playerNum);
int drawGameOver(int score, int clockscore);
int settings();
void resizeBg(Sprite &sprite);

#endif