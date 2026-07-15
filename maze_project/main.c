#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "maze.h"
#include "solve_maze.h"
#include "check_maze.h"



int main(int argc, char *argv[])
{
    if (argc > 4 || argc < 3) {
        fprintf(stderr, "invalid number of arguments\n");
        return EXIT_FAILURE;
    }

    struct maze *my_maze = maze_create();
    if (my_maze == NULL) {
        return EXIT_FAILURE;
    }

    FILE *input_file = NULL;
    input_file = fopen(argv[2], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file\n");
        return EXIT_FAILURE;
    }

    if (!maze_initialization(my_maze, input_file)) {
        fprintf(stderr, "Initialization of maze failed");
        destroy_maze(my_maze);
        fclose(input_file);
        return EXIT_FAILURE;
    }
    fclose(input_file);

    if (strcmp(argv[1], "check") == 0 && argc == 3) {
        if (!check_maze(my_maze)) {
            destroy_maze(my_maze);
            fprintf(stderr, "non - valid maze\n");
            return EXIT_FAILURE;
        }
    }

    else if (strcmp(argv[1], "solve") == 0 && argc == 4){
        if (!check_maze(my_maze)) {
            destroy_maze(my_maze);
            fprintf(stderr, "non - valid maze\n");
            return EXIT_FAILURE;
        }
        if (!solve_maze(my_maze)) {
            destroy_maze(my_maze);
            fprintf(stderr, "unsolvable maze\n");
            return EXIT_FAILURE;
        }
        eliminate_spaces_at_the_end_of_the_line(my_maze);

        FILE *output_file = NULL;
        output_file = fopen(argv[3], "w");
        if (output_file == NULL) {
            fprintf(stderr, "Error opening output file\n");
            destroy_maze(my_maze);
            return EXIT_FAILURE;
        }
        printf_maze_to_file(my_maze, output_file);
        fclose(output_file);

    } else {
        fprintf(stderr, "Wrong option choice, please give 'solve' of 'check'\n");
        destroy_maze(my_maze);
        return EXIT_FAILURE;
    }
    destroy_maze(my_maze);
    return EXIT_SUCCESS;
}
