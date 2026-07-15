#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "maze.h"
#include "check_maze.h"
#include "solve_maze.h"


bool check_maze (struct maze *maze)
{
    if (!check_invalid_characters(maze)) {
        fprintf(stderr, "invalid characters in maze\n");
        return false;
    }
    if (!check_sign_x(maze)) {
        fprintf(stderr, "problem with enteries X\n");
        return false;
    }
    if (!check_noncontinouse_components(maze)) {
        fprintf(stderr, "characters out of maze\n");
        return false;
    }
    maze_reset_from_T_characters(maze);
    if (!check_border_of_maze(maze)) {
        fprintf(stderr, "invalid bound of maze\n");
        return false;
    }
    maze_reset_from_T_characters(maze);
    return true;
}

bool solve_maze (struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    size_t i = 0;
    size_t j = 0;

    while (matrix[i][j] != 'X') {
        if (j == width - 1) {
            j = 0;
            i++;
        } else {
            j++;
        }
    }

    enum direction **direction_matrix = direction_matrix_create(height, width);
    if (direction_matrix == NULL) {
        return false;
    }
    matrix[i][j] = 'A';
    size_t max_number_of_iterations = height * width;
    size_t num_of_iterations = 0;
    while (!path_expander(maze, direction_matrix)) {
        if (num_of_iterations > max_number_of_iterations) {
            destroy_direction_matrix(direction_matrix, maze->hight);
            return false;
        }
        num_of_iterations++;
    }
    path_drawer(maze, direction_matrix);
    maze_eccesive_path_eliminator(maze);
    destroy_direction_matrix(direction_matrix, maze->hight);
    return true;
}
