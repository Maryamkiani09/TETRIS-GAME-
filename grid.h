
#include <SFML/Graphics.hpp> 
using namespace sf;

#define rows 20
#define column 10


void initializing_grid(Color grid[rows][column]);
void displaying_grid(Color grid[rows][column]);
void draw_grid(RenderWindow& window, Color grid[rows][column], RectangleShape& cell, float cellSize);
