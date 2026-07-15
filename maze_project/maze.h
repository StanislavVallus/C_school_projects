#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>
#include <stdio.h>

enum direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NON
};

struct maze
{
    char **matrix;
    char *start;
    size_t hight;
    size_t width;
};

/*
 * Creates Maze structure which will be used everywhere else
 */

struct maze *maze_create(void);

/*
 * function which provides maze check
 */

bool check_maze (struct maze *maze);

/*
 * calls function to solve maze
 */
bool solve_maze(struct maze *maze);

#endif // MAZE_H
