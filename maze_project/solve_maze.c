//
// Functions to solve maze
//

#include <malloc.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "maze.h"
#include "check_maze.h"
#include "solve_maze.h"


bool cell_expander(struct maze *maze, size_t cor_i, size_t cor_j, enum direction **direction_matrix)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    if (cor_i < height - 1) {
        if (matrix[cor_i + 1][cor_j] == ' ') {
            matrix[cor_i + 1][cor_j] = 'A';
            direction_matrix[cor_i + 1][cor_j] = UP;
        }
        if (matrix[cor_i + 1][cor_j] == 'X') {
            direction_matrix[cor_i + 1][cor_j] = UP;
            return true;
        }
    }
    if (cor_i != 0) {
        if (matrix[cor_i - 1][cor_j] == ' ') {
            matrix[cor_i - 1][cor_j] = 'A';
            direction_matrix[cor_i - 1][cor_j] = DOWN;
        }
        if (matrix[cor_i - 1][cor_j] == 'X') {
            direction_matrix[cor_i - 1][cor_j] = DOWN;
            return true;
        }
    }
    if (cor_j < width - 1) {
        if (matrix[cor_i][cor_j + 1] == ' ') {
            matrix[cor_i][cor_j + 1] = 'A';
            direction_matrix[cor_i][cor_j + 1] = LEFT;
        }
        if (matrix[cor_i][cor_j + 1] == 'X') {
            direction_matrix[cor_i][cor_j + 1] = LEFT;
            return true;
        }
    }
    if (cor_j != 0) {
        if (matrix[cor_i][cor_j - 1] == ' ') {
            matrix[cor_i][cor_j - 1] = 'A';
            direction_matrix[cor_i][cor_j - 1] = RIGHT;
        }
        if (matrix[cor_i][cor_j - 1] == 'X') {
            direction_matrix[cor_i][cor_j - 1] = RIGHT;
            return true;
        }
    }
    return false;
}

bool path_expander(struct maze *maze, enum direction **direction_matrix)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    bool is_maze_solved = false;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] == 'A') {
                if (cell_expander(maze, i, j, direction_matrix)) {
                    is_maze_solved = true;
                }
            }
        }
    }
    return is_maze_solved;
}

void path_drawer(struct maze *maze, enum direction **direction_matrix)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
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
    while (direction_matrix[i][j] != NON) {
        matrix[i][j] = 'o';
        if (direction_matrix[i][j] == LEFT){
            j--;
        } else if (direction_matrix[i][j] == RIGHT){
            j++;
        } else if (direction_matrix[i][j] == UP){
            i--;
        } else if (direction_matrix[i][j] == DOWN){
            i++;
        }
    }
    matrix[i][j] = 'o';
}

void maze_eccesive_path_eliminator(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] == 'A') {
                matrix[i][j] = ' ';
            }
        }
    }
}

size_t last_occurence_of_nonempty_letter_in_line(char *line)
{
    size_t last_occurence = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        if (line[index] != ' ') {
            last_occurence = index;
        }
        index++;
    }
    return last_occurence;
}

void eliminate_spaces_at_the_end_of_the_line(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        size_t last_character = last_occurence_of_nonempty_letter_in_line(matrix[i]);
        matrix[i][last_character + 1] = '\0';
    }
}

void printf_maze_to_file(struct maze *maze, FILE *output)
{
    char **matrix = maze->matrix;
    size_t i = 0;
    while (matrix[i] != NULL) {
        size_t j = 0;
        while (matrix[i][j] != '\0') {
            if (matrix[i][j] == ' ') {
                fprintf(output, " ");
            } else {
                fprintf(output, "%c", matrix[i][j]);
            }
            j++;
        }
        fprintf(output, "\n");
        i++;
    }
}

void destroy_maze_matrix(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void destroy_maze(struct maze *maze)
{
    destroy_maze_matrix(maze);
    free(maze);
}

void destroy_direction_matrix(enum direction **direction_matrix, size_t height)
{
    for (size_t i = 0; i < height; i++) {
        free(direction_matrix[i]);
    }
    free(direction_matrix);
}
