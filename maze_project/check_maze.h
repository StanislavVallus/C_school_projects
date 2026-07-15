//
// Created by stank on 5/14/2024.
//

#ifndef CHECK_MAZE_H
#define CHECK_MAZE_H


#include <stdbool.h>
#include <stdio.h>

/*
 * reads one line from input
 */
char *read_line(FILE *input);

/*
 * loads an input line by line, calling read_line()
 */
char **matrix_load(FILE *input);

/*
 * alignes the matrix
 */
bool matrix_align(char **matrix);

/*
 * returns height of matrix
 */
size_t get_matrix_height(char **matrix);

/*
 * initialize maze to beginning state
 */
bool maze_initialization(struct maze *maze, FILE *file);

/*
 * check sign X and its neighbour signs
 */
bool check_sign_x(struct maze *maze);

/*
 *check invalid characters in input
 */
bool check_invalid_characters(struct maze *maze);

/*
 * check whether maze doesnt contain components out of main maze
 */
bool check_noncontinouse_components(struct maze *maze);

/*
 * reset from T characters - my help function
 */
void maze_reset_from_T_characters(struct maze *maze);

/*
 * initialize snake for snake controll
 */
bool snake_initialization(struct maze *maze);

/*
 * check whether maze has two sgns of X on the border
 */
bool check_border_of_maze(struct maze *maze);

/*
 * eliminates the initial spaces in matrix
 */
void matrix_initial_space_eliminator(char **matrix);

/*
 * eliminates initial lines in matrix
 */
void matrix_initial_empty_lines_eliminator(char **matrix);

/*
 * return width of matrix
 */
size_t get_matrix_width(char **matrix);

/*
 * fills spaces with dots
 */
void maze_dot_fuller(char **matrix);

/*
 * destroys matrix
 */
void destroy_maze_matrix(struct maze *maze);

/*
 * destroys direction matrix
 */
void destroy_direction_matrix(enum direction **direction_matrix, size_t height);

/*
 * creates direction matrix for two functions
 */
enum direction **direction_matrix_create(size_t height, size_t width);

#endif //CHECK_MAZE_H
