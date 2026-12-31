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
// Loads shared resources, then loops through the menu and game modes until Exit.
void runApp();

// Main menu choice: 0 New Game, 1 Resume, 2 High Scores, 3 Settings, 4 Exit.
int menu();
// Mode choice: 0 one player, 1 two players, 2 Back.
int newgame();
// Both gameplay functions return 1 when the result screen requests a replay.
int player1(bool, Sprite enemies[], const int ENEMY_COUNT = 4);
int player2(bool, Sprite enemies[], const int ENEMY_COUNT = 4);
// Returns 1 to resume, 2 after saving for the main menu, or -1 if the window closes.
int pause(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score = 0);
// Returns the chosen map: 1 (Road1.jpg) or 2 (Road2.jpg).
int maps();
int scorewindow();
void Loading();
void intro();
// Sorts the five high scores in descending order.
void sorter(int arr[5]);
// Adds the run to highscores.txt if it beats fifth place. Returns 1 when the table changed.
int highscores(int cscore);
// Raises road and traffic speed and narrows the traffic gap, at most one step per second.
void speedupdater(Clock &speedupdater);
// Restores savedgame.txt and deletes it. Returns 0 if there is no save, 1 for solo, 2 for two players.
int loader(Sprite enemies[]);
void game_save(Sprite enemies[], float oldspeed, float oldenemyspeed, int oldgap, int score = 0);
void startCountdown();
// The result screens return 1 to play again or 0 for the main menu.
int drawWinner(int playerNum);
int drawGameOver(int score, int clockscore);
int settings();
// Stretches a background sprite to fill the window.
void resizeBg(Sprite &sprite);

#endif