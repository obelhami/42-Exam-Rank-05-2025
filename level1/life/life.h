#pragma once

typedef struct s_game
{
    int width;
    int height;
    int iterations;
    int draw;
    char **board;
    char alive;
    char dead;
    int i;
    int j;

}t_game;
