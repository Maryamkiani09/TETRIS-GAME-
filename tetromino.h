#pragma once
#include <SFML/Graphics.hpp>
#include "grid.h"
using namespace sf;

const int Z[4][4] = { {1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0} };
const int S[4][4] = { {0,0,1,1},{0,1,1,0},{0,0,0,0},{0,0,0,0} };
const int I[4][4] = { {0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0} };
const int T[4][4] = { {0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0} };
const int O[4][4] = { {0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0} };
const int J[4][4] = { {1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0} };
const int L[4][4] = { {1,1,1,0},{0,0,1,0},{0,0,0,0},{0,0,0,0} };

void drawblocks(RenderWindow& window, const int (*shape)[4], float cellsize, Color color, int starting_row, int starting_col);

bool collision(Color grid[rows][column], const int (*shape)[4], int gridrow, int gridcolumns);
void stopping_block(Color grid[rows][column], const int (*shape)[4], int gridrow, int gridcolumns, Color Block_color);
int remove_rows(Color grid[rows][column]);
void rotating_blocks(Color grid[rows][column], int shape[4][4], int current_row, int current_col);

