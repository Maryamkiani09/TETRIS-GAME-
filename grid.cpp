#include <SFML/Graphics.hpp> 
#include <iostream>
#include "grid.h"
using namespace std;
using namespace sf;

void initializing_grid(Color grid[rows][column])
{
    for (int grid_rows = 0; grid_rows < rows; grid_rows++)
    {
        for (int grid_col = 0; grid_col < column; grid_col++)
        {
            grid[grid_rows][grid_col] = Color::Transparent;
        }
    }
}
void displaying_grid(Color grid[rows][column])
{
    for (int grid_rows = 0; grid_rows < rows; grid_rows++)
    {
        for (int grid_col = 0; grid_col < column; grid_col++) {
            if(grid[grid_rows][grid_col] == Color::Transparent)
            {
                cout << "O "; }
            else
            {
                cout << "X";
            }
        }
        cout << endl; 
        }
       
}
void draw_grid(RenderWindow& window, Color grid[rows][column], RectangleShape& cell, float cellSize)
{
    // Render the grid
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < column; j++)
        {
            //j*cellsize calculates the horizontal x_coordinate position 
            //i*cellsize calculates the vertical y_coordinate position 
            cell.setPosition(j * cellSize, i * cellSize);

            if (grid[i][j] != Color::Transparent) {
                cell.setFillColor(grid[i][j]); // Use the cell's color
            }
            else {
                cell.setFillColor(Color(50, 50, 50)); // Default empty color
            }
            window.draw(cell);
            }
        }
    
RectangleShape pixelline(Vector2f( cellSize, 1.0f));
    pixelline.setFillColor(Color::Black);

    for (int i = 0; i <= rows; i++)
    {   //horizontal
        // here col*cells =width and 1.0f =height 
        // creating 1pixeline for grid in rows
        pixelline.setSize(Vector2f(column * cellSize, 1.0f));
        pixelline.setPosition(0, i * cellSize);
        window.draw(pixelline);
    }

    for (int j = 0; j <= column; j++)
    {   //vertical
        //vecotr2f basically handles position and size
        //creating 1 pixelline for the grid in columns
        pixelline.setSize(Vector2f(1.0f, rows * cellSize));
        pixelline.setPosition(j * cellSize, 0);
        window.draw(pixelline);
    }
}