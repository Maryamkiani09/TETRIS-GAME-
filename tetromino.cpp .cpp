#include <iostream>
#include <SFML/Graphics.hpp>
#include "tetromino.h"
#include "grid.h"
#include "score.h"

using namespace std;
using namespace sf;
static int score = 0;
void drawblocks(RenderWindow& window, const int (*shape)[4], float cellsize, Color color, int starting_row, int starting_col)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++) {
            if (shape[i][j] == 1)
            {
                // using cellsize -1 instead cellsize  to remove 1 pixel from the blocks
                RectangleShape pixel(Vector2f(cellsize - 1, cellsize - 1));
                pixel.setPosition((starting_col + j) * cellsize, (starting_row + i) * cellsize);
                pixel.setFillColor(color);
                window.draw(pixel);
            }
        }
    }
}
bool collision(Color grid[rows][column], const int (*shape)[4], int gridrow, int gridcolumns)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (shape[i][j] == 1)
            {
                // converting shape rows and column to grid rows column 
                int grid_row = gridrow + i;
                int grid_col = gridcolumns + j;

                if (grid_row >= rows || grid_row < 0 || grid_col < 0 || grid_col >= column || (grid[grid_row][grid_col] != Color::Transparent))
                    // checking if the block touches grid boundries 
                    return true;
                //checking if there is any other block present in the grid
            }
        }
    }
    return false;
}
void stopping_block(Color grid[rows][column], const int (*shape)[4], int gridrow, int gridcolumn, Color color)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (shape[i][j] == 1)

            {
                int grid_row = gridrow + i;
                int grid_col = gridcolumn + j;
                if (grid_row < rows && grid_col >= 0 && grid_col < column)
                {
                    grid[grid_row][grid_col] = color;
                }
            }
        }
    }
}

int remove_rows(Color grid[rows][column])
{
    int count = 0;
    for (int i = rows - 1; i >= 0; i--)
    {
        bool complete_row = true;
        for (int j = 0; j < column; j++)
        {
            if (grid[i][j] == Color::Transparent)
            {
                complete_row = false;
                break;
            }
        }

        if (complete_row)
        {
            // clearing  the row
            for (int j = 0; j < column; j++)
            {
                grid[i][j] = Color::Transparent;
            }
            //shfting the rows above down
            for (int k = i; k > 0; k--)
            {
                for (int j = 0; j < column; j++)
                {
                    grid[k][j] = grid[k - 1][j];
                }
            }

            // clearing  the top row
            for (int j = 0; j < column; j++)
            {
                grid[0][j] = Color::Transparent;
            }
            i++;
            count++;
        }
    }
    score += count * 100;
    return count;
}

void rotating_blocks(Color grid[rows][column], int shape[4][4], int current_row, int current_col) {
    int temp[4][4] = {};
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            temp[j][3 - i] = shape[i][j];
        }
    }
    //now checking for collision 
    if (!collision(grid, temp, current_row, current_col))
    {
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                //if no collision then rotating 
                shape[i][j] = temp[i][j];
            }
        }
    }
}