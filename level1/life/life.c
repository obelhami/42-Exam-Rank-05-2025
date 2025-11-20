#include "life.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

void free_board(t_game *game);

int init_game(t_game *game, char** arv)
{
    game->width = atoi(arv[1]);
    game->height = atoi(arv[2]);
    game->iterations = atoi(arv[3]);
    game->i = 0;
    game->j = 0;
    game->draw = 0;
    game->alive = 'O';
    game->dead = ' ';
    game->board = malloc(game->height * sizeof(char*));
    if(!game->board)
    return -1;
    for(int i = 0; i < game->height; i++)
    {
        game->board[i] = malloc(game->width * sizeof(char));
        if(!game->board[i])
        {
            free_board(game);
            return -1;
        }
        for(int j = 0; j < game->width; j++)
        {
            game->board[i][j] = ' ';
        }
        // printf("here \n");
    }
    return 0;
}

int count_neighbors(t_game *game, int i, int j)
{
    int count = 0;

    for(int di = -1; di < 2; di++)
    {
        for(int dj = -1; dj < 2; dj++)
        {
            if (dj == 0 && di == 0)
                continue;
            
            int ni = di + i;
            int nj = dj + j;
            if (ni >= 0 && ni < game->height && nj >= 0 && nj < game->width)
            {
                if (game->board[ni][nj] == game->alive)
                    count++;
            }
        }   
    }
    return count;
}

int play(t_game* game)
{
	char** temp = (char**)malloc((game->height) * sizeof(char *));
	if(!temp)
		return(-1);
	for(int i = 0; i < game->height; i++)
	{
		temp[i] = (char *)malloc((game->width) * sizeof(char));
		if(!(temp[i]))
			return(-1);
	}

	for(int i = 0; i < game->height; i++)
	{
		for(int j = 0; j < game->width; j++)
		{
			int neighbors = count_neighbors(game, i, j);
			if(game->board[i][j] == game->alive) {
				if(neighbors == 2 || neighbors == 3) {
					temp[i][j] = game->alive;
				}
				else
					temp[i][j] = game->dead;
			}
			else {
				if(neighbors == 3) {
					temp[i][j] = game->alive;
				}
				else
					temp[i][j] = game->dead;
			}
		}
	}

	free_board(game);
	game->board = temp;
	return(0);
}


void fill_board(t_game* game)
{
    int flag = 0;
    char buffer;

    while(read(0, &buffer, 1))
    {
        // printf("buffer ==> %c", buffer);
        flag = 0;
        if(buffer == 'w')
        {
            if(game->i > 0)
                game->i--;
        }
        else if (buffer == 'a')
        {
            if(game->j > 0)
                game->j--;
        }
        else if(buffer == 's')
        {
            if(game->i < game->height - 1)
                game->i++;
        }
        else if (buffer == 'd')
        {
            if(game->j < game->width - 1)
                game->j++;
        }
        else if (buffer == 'x')
        {
            game->draw = !game->draw;
        }
        else
            flag = 1;
        
        if (game->draw && flag == 0)
        {
            if (game->i >= 0 && game->j >= 0 && game->i < game->height && game->j <game->width )
                game->board[game->i][game->j] = game->alive;
        }
    }
}

void draw_board(t_game *game)
{
    for (size_t i = 0; i < game->height; i++)
    {
        for(size_t j = 0; j < game->width; j++)
        {
            write(1, &game->board[i][j] , 1);
        }
        write(1, "\n", 1);
    }
}

void free_board(t_game *game)
{
    if (game->board)
    {
        for(int i = 0; i < game->height; i++)
        {
            if(game->board[i])
                free(game->board[i]);
        }
        free(game->board);
    }
}

int main(int arc, char **arv)
{
    if (arc != 4)
        return 1;
    t_game game;

    if(init_game(&game, arv) == -1)
        return 1;
    fill_board(&game);
    for (int i = 0; i < game.iterations ; i++)
    {
        if(play(&game) == -1)
        {
            free_board(&game);
            return 1;
        }
    }
    draw_board(&game);
    free_board(&game);
    return 0;
}