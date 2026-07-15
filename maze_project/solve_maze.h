//
// Created by stank on 5/14/2024.
//

#ifndef SOLVE_MAZE_H
#define SOLVE_MAZE_H


#include <stdbool.h>
#include <stdio.h>

/*
 * does what it says:)
 */
void eliminate_spaces_at_the_end_of_the_line(struct maze *maze);

/*
 * print maze to file
 */
void printf_maze_to_file(struct maze *maze, FILE *output);

/*
 * destroys maze
 */
void destroy_maze(struct maze *maze);

/*
 * basically bfs
 */
bool path_expander(struct maze *maze, enum direction **direction_matrix);

/*
 * draws path to matrix as a sequence of 'o'-s
 */
void path_drawer(struct maze *maze, enum direction **direction_matrix);

/*
 * eliminates excesive path signs
 */
void maze_eccesive_path_eliminator(struct maze *maze);

#endif //SOLVE_MAZE_H
