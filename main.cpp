#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "grid.h"
#include "tetromino.h"
//#include<conio.h>
#include"score.h"

using namespace sf;
using namespace std;
bool waitforKeyPress(sf::RenderWindow& window) {
    Event event;

    while (window.waitEvent(event)) {
        if (event.type == Event::Closed) {
            window.close();
            return false; // Exit if the window is closed
        }
        if (event.type == Event::KeyPressed) {
            return true; // Return true on any key press
        }
    }
    return false;
}


int main() {
    RenderWindow window(VideoMode(800, 600), "Tetris");
    score = 0;
    int highscore = loadHighScores();
    Font font;
    if (!font.loadFromFile("Alien.ttf")) {
        cerr << "Error loading font!" << endl;
        return -1;
    }
    Texture keyboardTexture;
    if (!keyboardTexture.loadFromFile("arrows.png")) {
        cerr << "Error loading keyboard image!" << endl;
        return -1;
    }


    Sprite keyboardSprite;
    keyboardSprite.setTexture(keyboardTexture);
    keyboardSprite.setPosition(500, 220); // Adjust position
    keyboardSprite.setScale(0.2f, 0.2f);

    Text title("CONTROL OPTIONS", font, 40);
    title.setPosition(250, 20);
    title.setFillColor(Color::White);



    Text keyboardLabel("KEYBOARD CONTROLS", font, 30);
    keyboardLabel.setPosition(50, 120);
    keyboardLabel.setFillColor(Color::White);

    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(500, 50);
    scoreText.setString("Score: " + to_string(score));
    Text highScoreText;
    highScoreText.setFont(font);
    highScoreText.setCharacterSize(24);
    highScoreText.setFillColor(Color::White);
    highScoreText.setPosition(500, 100);
    highScoreText.setString("High Score: " + to_string(highscore));
    Text instructions(

        "Arrow Keys:\n\n"
        "  UP       Rotate \n"
        "  LEFT     Move Left\n"
        "  RIGHT    Move Right\n"
        "\n Press any key to continue",
        font, 25);
    instructions.setPosition(50, 200);
    instructions.setFillColor(Color::White);




    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
        }


        window.clear(Color::Black);


        window.draw(title);
        window.draw(keyboardSprite);
        window.draw(keyboardLabel);
        window.draw(instructions);


       
        window.display();
        if (waitforKeyPress(window)) {
            break;
        }
    }


    srand(static_cast<unsigned int>(time(0)));

    Color grid[rows][column];
    initializing_grid(grid);
    displaying_grid(grid);



    RectangleShape cell(Vector2f(30.0f, 30.0f));
    cell.setFillColor(Color(50, 50, 50));

    float cellsize = 30.0f;

    int starting_row = 0;
    int starting_col = column / 2 - 1;

    const int(*blocks[])[4] = { Z, S, I, L, J, O, T };
    Color blockscolor[] =
    {
        //color list
Color(255, 46, 47),  //red
Color(60, 180, 60),  //green
Color(30, 144, 255), //blue
Color(255, 165, 0),  //orange
Color(138, 43, 226), //violet
Color(255, 215, 0),  //yellow
Color(186, 85, 211)  //orchid/pink
    };

    int index = rand() % 7;
    //const int (*shape)[4] = blocks[index];
    int shape[4][4];
    Color Block_color = blockscolor[index];

    //copying block shape
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            shape[i][j] = blocks[index][i][j];
        }
    }

    Clock clock;
    float dropDelay = 0.5f; //delay time for blocks to drop
    float timeSinceLastDrop = 0.0f;

    //key pressing 
    bool leftpressed = false;
    bool rightpressed = false;
    bool downpressed = false;
    bool uppressed = false;
    bool gameover = false;
    while (window.isOpen())
    {
        window.draw(scoreText);
        window.draw(highScoreText);

        float deltaTime = clock.restart().asSeconds(); // Get time elapsed since last frame
        timeSinceLastDrop += deltaTime;
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
            // key pressing events 
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Left && !leftpressed)
                {
                    if (!collision(grid, shape, starting_row, starting_col - 1))
                    {
                        starting_col--;
                    }
                    leftpressed = true;  // Set the key as pressed
                }
                if (event.key.code == Keyboard::Right && !rightpressed)
                {
                    if (!collision(grid, shape, starting_row, starting_col + 1))
                    {
                        starting_col++;
                    }
                    rightpressed = true;// key is pressed now
                }
                if (event.key.code == Keyboard::Down && !downpressed)
                {
                    if (!collision(grid, shape, starting_row + 1, starting_col))
                    {
                        starting_row++;
                    }
                    downpressed = true;// the key is pressed
                }
                if (event.key.code == Keyboard::Up && !uppressed)
                {
                    rotating_blocks(grid, shape, starting_row, starting_col);
                    uppressed = true;
                }
                //drawblocks(window, shape, 30.0f, Block_color, starting_row, starting_col);
            }
            if (event.type == Event::KeyReleased)
            {
                if (event.key.code == Keyboard::Left)
                {
                    leftpressed = false;  //reseting key press state
                }
                if (event.key.code == Keyboard::Right)
                {
                    rightpressed = false;  //reseting key press state
                }
                if (event.key.code == Keyboard::Down)
                {
                    downpressed = false;
                }
                if (event.key.code == Keyboard::Up)
                {
                    uppressed = false;
                }
            }
        }

        // handling block dropping every drop delay seconds
        if (timeSinceLastDrop >= dropDelay)
        {
            timeSinceLastDrop = 0.0f;
            if (collision(grid, shape, starting_row + 1, starting_col))
            {
                stopping_block(grid, shape, starting_row, starting_col, Block_color);
                if (!gameover) {
                    score += 50;
                    if (score > highscore) {
                        highscore = score;
                        saveHighScore(highscore);
                        highScoreText.setString("High Score: " + to_string(highscore));
                    }
                    scoreText.setString("Score: " + to_string(score));
                }
                int rows_cleared = remove_rows(grid);
                if (rows_cleared > 0) {
                    if (!gameover) {
                        score += rows_cleared * 100;
                        scoreText.setString("Score: " + to_string(score));
                    }
                }
                if (collision(grid, shape, 0, starting_col))//if collision at starting row then game over
                {
                    gameover = true;
                }
                else
                {
                    int index = rand() % 7;
                    //shape = blocks[index];
                    for (int i = 0; i < 4; i++) {
                        for (int j = 0; j < 4; j++) {
                            shape[i][j] = blocks[index][i][j];  // Copy new shape
                        }
                    }
                    Block_color = blockscolor[index];

                    starting_row = 0;
                    starting_col = column / 2 - 1;
                }
            }
            else
            {
                starting_row++;
            }
            if (gameover == true)
            {
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < column; j++)
                    {
                        {
                            grid[i][j] = Color(12, 12, 100);
                            //converting all blocks into same color to show game is over
                            window.clear(Color(50, 50, 50)); 
                           //draw_grid(window, grid, cell, 30.0f); 
                            window.display();
                        }
                    }
                }
            }if (gameover) {
                if (score > highscore) {
                    saveHighScore(highscore);
                    highScoreText.setString("High Score: " + to_string(highscore));
                }
                Text gameOver("Game Over!", font, 50);
                gameOver.setPosition(250, 200);
                gameOver.setFillColor(Color::Red);
                Text finalScoreText("Final Score: " + to_string(score), font, 40);
                finalScoreText.setPosition(250, 300);
                finalScoreText.setFillColor(Color::White);

                //window.clear(Color::Black);
                window.draw(gameOver);
                window.draw(finalScoreText);
                window.display();


            }
            else {
                window.clear(Color(50, 50, 50));
                draw_grid(window, grid, cell, 30.0f);

                drawblocks(window, shape, 30.0f, Block_color, starting_row, starting_col);


                /*  if (gameover) {
                      if (score > highscore) {
                          saveHighScore(score);
                      }
                      break;
                      Text gameOver("Game Over!", font, 50);
                      gameOver.setPosition(250, 200);
                      gameOver.setFillColor(Color::Red);
                      Text finalScoreText("Final Score: " + to_string(score), font, 40);
                      finalScoreText.setPosition(250, 300);
                      finalScoreText.setFillColor(Color::White);

                      window.clear(Color::Black);
                      window.draw(gameOver);
                      window.draw(finalScoreText);
                      window.display();
                  }*/
                window.draw(highScoreText);
                window.draw(scoreText);
                window.display();
            }
        }



    }
    return 0;
}
