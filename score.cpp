#include <iostream>
#include <fstream>
#include <vector>
#include "score.h"
#include<string>
#include<sstream>
using namespace std;
const string FILE_PATH = "scores.txt";
int score = 0;
int highscore = 0;

void bubbleSortDescending(vector<int>& scores) {
    int n = scores.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (scores[j] < scores[j + 1]) {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }
}

int loadHighScores() {
    ifstream infile(FILE_PATH);
    int highscore = 0;
    if (infile.is_open()) {
        infile >> highscore;
        
        infile.close();
       /* if (!line.empty()) {
            highscore = stoi(line);
        }*/
       
    }
    else {
        cout << "Error opening file for loading high score!" << endl;
        //highscore = 0;
    }
    return highscore;
}


void saveHighScore(int score)
{
   //vector<int> scores = loadHighScores();
    //scores.push_back(highscore);
/*

    bubbleSortDescending(scores);*/

    //ofstream file("scores.txt");
    //if (file.is_open()) {
    //    file << highscore; // Save the high score
    //    file.close();
    //}
    ofstream outfile(FILE_PATH, ios::trunc);  // Open file for writing, overwrite existing content
    if (outfile.is_open()) {
        outfile << score;
        outfile.close(); 
    }
    else {
        cout << "Error opening file for saving high score!" << endl;
    }
}
//void updateScore(int point) { 
//    score += point;
//}
