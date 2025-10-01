
#include <iostream>
#include "grid.h"
#include "tetromino.h"
#include<vector>
using namespace std;
extern int score;
extern int highscore;
extern const string
FILE_PATH /*= "scores.txt"*/;  // Relative path to the scores file

void bubbleSortDescending(vector<int>& scores);
void saveHighScore(int scores);
int loadHighScores();
//void displayHighScores(const vector<int>& scores);

