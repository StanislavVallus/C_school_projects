//
// This file contains functions to load and check maze
//

#include <ctype.h>
#include <malloc.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "maze.h"
#include "check_maze.h"

char *read_line(FILE *input)
{
    char *buffer = NULL;
    size_t alloc_size = 1;
    size_t size = 0;
    int letter = fgetc(input);
    //EOF check, returns null if there is EOF
    if (letter == EOF) {
        return NULL;
    }

    while (letter != EOF && letter != '\n') {
        if ((size + 1) >= alloc_size) {
            alloc_size++;
            char *tmp_buffer = (char *) realloc(buffer, (alloc_size + 1) * sizeof(char));
            if (tmp_buffer == NULL) {
                fprintf(stderr, "REALLOCATION FAILED");
                free(buffer);
                return NULL;
            }
            buffer = tmp_buffer;
        }
        buffer[size] = (char) letter;
        size++;
        letter = fgetc(input);
    }

    if (buffer == NULL) {
        char *tmp_buffer = (char *) realloc(buffer, alloc_size * sizeof(char));
        if (tmp_buffer == NULL) {
            fprintf(stderr, "REALLOCATION FAILED");
            free(buffer);
            return NULL;
        }
        buffer = tmp_buffer;
    }

    buffer[size] = '\0';
    return buffer;
}

char **matrix_load(FILE *input)
{
    char **matrix = NULL;
    size_t alloc_size = 1;
    size_t size = 0;
    char *line = read_line(input);
    if (line == NULL) {
        printf("empty maze\n");
        return NULL;
    }

    while (line != NULL) {
        if ((size + 1) >= alloc_size) {
            alloc_size++;
            char **tmp_matrix = (char **) realloc(matrix, (alloc_size + 1) * sizeof(char *));
            if (tmp_matrix == NULL) {
                fprintf(stderr, "REALLOCATION of matrix FAILED");
                free(matrix);
                return NULL;
            }
            matrix = tmp_matrix;
        }
        matrix[size] = line;
        size++;
        line = read_line(input);
    }
    matrix[size] = NULL;
    return matrix;
}

size_t get_matrix_width(char **matrix)
{
    size_t i = 0;
    size_t max_length = 0;
    while (matrix[i] != NULL) {
        if (strlen(matrix[i]) > max_length) {
            max_length = strlen(matrix[i]);
        }
        i++;
    }
    return max_length; //have to count in '/0' sign
}

size_t get_matrix_height(char **matrix)
{
    size_t height = 0;
    size_t i = 0;
    while (matrix[i] != NULL) {
        height++;
        i++;
    }
    return height;
}

bool matrix_align(char **matrix)
{
    size_t matrix_width = get_matrix_width(matrix);
    size_t i = 0;
    while (matrix[i] != NULL) {
        size_t curr_line_length = strlen(matrix[i]);

        char *tmp_line = (char *) realloc(matrix[i], (matrix_width + 1) * sizeof(char));
        if (tmp_line == NULL) {
            fprintf(stderr, "problem with reallocation\n");
            return false;
        }
        matrix[i] = tmp_line;
        memset(matrix[i] + curr_line_length, ' ', matrix_width - curr_line_length);
        matrix[i][matrix_width] = '\0';
        i++;
    }
    return true;
}

void maze_dot_fuller(char **matrix)
{
    size_t height = get_matrix_height(matrix);
    size_t width = get_matrix_width(matrix);
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (isspace(matrix[i][j])) {
                matrix[i][j] = ' ';
            }
        }
    }
}

size_t minimal_initial_spaces_calculator(char **matrix)
{
    size_t height = get_matrix_height(matrix);
    size_t min_spaces = get_matrix_width(matrix);
    for (size_t i = 0; i < height; i++) {
        size_t j = 0;
        size_t spaces = 0;
        while (matrix[i][j] == ' ') {
            j++;
            spaces++;
        }
        if (spaces < min_spaces) {
            min_spaces = spaces;
        }
    }
    return min_spaces;
}

void matrix_initial_space_eliminator(char **matrix)
{
    size_t spaces = minimal_initial_spaces_calculator(matrix);
    size_t height = get_matrix_height(matrix);
    size_t width = get_matrix_width(matrix);
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width - 1; j++) {
            matrix[i][j] = matrix[i][j + spaces];
        }
        matrix[i][width - spaces] = '\0';
    }
}

bool is_line_empty(char *line)
{
    size_t num_of_chars = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        if (line[i] != ' ') {
            num_of_chars++;
        }
        i++;
    }
    if (num_of_chars == 0) {
        return true;
    }
    return false;
}

size_t minimal_empty_lines_calculator(char **matrix)
{
    size_t num_of_empty_lines = 0;
    size_t i = 0;
    while (is_line_empty(matrix[i])) {
        i++;
        num_of_empty_lines++;
    }
    return num_of_empty_lines;
}

void matrix_initial_empty_lines_eliminator(char **matrix)
{
    size_t empty_lines = minimal_empty_lines_calculator(matrix);
    size_t height = get_matrix_height(matrix);
    if (empty_lines > 0) {
        for (size_t i = 0; i < height - empty_lines; i++) {
            strcpy(matrix[i], matrix[empty_lines + i]);
        }
        for (size_t i = height - empty_lines; i < height; i++) {
            free(matrix[i]);
            matrix[i] = NULL;
        }
    }
}

size_t ending_empty_lines_calculator(char **matrix)
{
    size_t height = get_matrix_height(matrix);
    size_t empty_lines = 0;
    size_t i = 0;
    while (is_line_empty(matrix[height - i - 1])) {
        i++;
        empty_lines++;
    }
    return empty_lines;
}

void matrix_end_empty_lines_eliminator(char **matrix)
{
    size_t height = get_matrix_height(matrix);
    size_t empty_lines = ending_empty_lines_calculator(matrix);
    for (size_t i = 0; i < empty_lines; i++) {
        free(matrix[height - 1 - i]);
        matrix[height - 1 - i] = NULL;
    }
}

struct maze *maze_create(void)
{
    struct maze *maze = (struct maze *) malloc(sizeof(struct maze));
    if (maze == NULL) {
        fprintf(stderr, "error with maze allocation");
        return NULL;
    }
    return maze;
}

bool maze_initialization(struct maze *maze, FILE *file)
{
    char **matrix = matrix_load(file);
    if (matrix == NULL) {
        return false;
    }

    if (!matrix_align(matrix)) {
        return false;
    };
    maze_dot_fuller(matrix);
    matrix_end_empty_lines_eliminator(matrix);
    matrix_initial_empty_lines_eliminator(matrix);
    matrix_initial_space_eliminator(matrix);
    maze->matrix = matrix;
    maze->width = get_matrix_width(matrix);
    maze->hight = get_matrix_height(matrix);
    return true;
}

bool check_bound_neighbours_of_x(struct maze *maze, size_t i, size_t j) {
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;

    if ((i == 0 && j == 0) || (i == height - 1 && j == width - 1) ||
        (i == 0 && j == width - 1) || (i == height - 1 && j == 0)) {
        return false;
    }

    if (i == 0) {
        return (matrix[i][j - 1] == '#' && matrix[i][j + 1] == '#' &&
                (matrix[i + 1][j] == ' ' || matrix[i + 1][j] == 'X'));
    }
    if (i == height - 1) {
        return (matrix[i][j - 1] == '#' && matrix[i][j + 1] == '#' &&
                (matrix[i - 1][j] == ' ' || matrix[i - 1][j] == 'X'));
    }
    if (j == 0) {
        return (matrix[i - 1][j] == '#' && matrix[i + 1][j] == '#' &&
                (matrix[i][j + 1] == ' ' || matrix[i][j + 1] == 'X'));
    }
    if (j == width - 1) {
        return (matrix[i - 1][j] == '#' && matrix[i + 1][j] == '#' &&
                (matrix[i][j - 1] == ' ' || matrix[i][j - 1] == 'X'));
    }

    return false;
}

bool check_neighbours_of_x(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    if (j_cor == 0 || j_cor == width - 1 || i_cor == 0 || i_cor == height - 1) {
        return check_bound_neighbours_of_x(maze, i_cor, j_cor);
    }

    if (matrix[i_cor - 1][j_cor] == '#' && matrix[i_cor + 1][j_cor] == '#') {
        if (matrix[i_cor][j_cor - 1] == ' ' && matrix[i_cor][j_cor + 1] == ' ') {
            return true;
        }
        if (matrix[i_cor][j_cor - 1] == 'X' || matrix[i_cor][j_cor + 1] == 'X') {
            return true;
        }
    }
    if (matrix[i_cor][j_cor - 1] == '#' && matrix[i_cor][j_cor + 1] == '#') {
        if (matrix[i_cor - 1][j_cor] == ' ' && matrix[i_cor + 1][j_cor] == ' ') {
            return true;
        }
        if (matrix[i_cor - 1][j_cor] == 'X' || matrix[i_cor + 1][j_cor] == 'X') {
            return true;
        }
    }
    return false;
}

bool check_sign_x(struct maze *maze)
{
    size_t num_of_x = 0;
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] != 'X') {
                continue;
            }
            num_of_x++;
            if (!check_neighbours_of_x(maze, i, j)) {
                return false;
            }
        }
    }
    return (num_of_x == 2);
}

bool check_invalid_characters(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] != ' ' && matrix[i][j] != 'X' && matrix[i][j] != '#') {
                return false;
            }
        }
    }
    return true;
}

void replace_symbol(struct maze *maze, size_t i, size_t j)
{
    if (maze->matrix[i][j] == 'X') {
        maze->matrix[i][j] = 'Y';
    }
    if (maze->matrix[i][j] == '#') {
        maze->matrix[i][j] = 'T';
    }
}

size_t apply_changes(struct maze *maze, size_t i, size_t j) {
    char **matrix = maze->matrix;
    size_t num_of_changes = 0;

    if (matrix[i][j] == 'T' || matrix[i][j] == 'Y') {
        if ((i != 0 && matrix[i - 1][j] == '#') || (i != 0 && matrix[i - 1][j] == 'X')) {
            replace_symbol(maze, i - 1, j);
            num_of_changes++;
        }
        if ((i != maze->hight - 1 && matrix[i + 1][j] == '#') || (i != maze->hight - 1 && matrix[i + 1][j] == 'X')) {
            replace_symbol(maze, i + 1, j);
            num_of_changes++;
        }
        if ((j != 0 && matrix[i][j - 1] == '#') || (j != 0 && matrix[i][j - 1] == 'X')) {
            replace_symbol(maze, i, j - 1);
            num_of_changes++;
        }
        if ((j != maze->width - 1 && matrix[i][j + 1] == '#') || (j != maze->width - 1 && matrix[i][j + 1] == 'X')) {
            replace_symbol(maze, i, j + 1);
            num_of_changes++;
        }
    }
    return num_of_changes;
}

size_t matrix_component_spreading(struct maze *maze) {
    size_t width = maze->width;
    size_t height = maze->hight;
    size_t num_of_changes = 0;

    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            num_of_changes += apply_changes(maze, i, j);
            num_of_changes += apply_changes(maze, i, j);
            num_of_changes += apply_changes(maze, i, j);
        }
    }
    return num_of_changes;
}

void spread_first_wall_character(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    if (matrix[i_cor][j_cor] == '#') {
        matrix[i_cor][j_cor] = 'T';
    }
    if (matrix[i_cor][j_cor] == 'X') {
        matrix[i_cor][j_cor] = 'Y';
    }
    while (matrix_component_spreading(maze) > 0) {
    }
}

/*
 * in this function we have spreaded first wall character into T-s and X (eneteries)
 * into Y
 */
bool are_uncontinouse_components_in_matrix(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;

    for (size_t i = 0; i < height; i++) {
        bool we_are_inside = false;
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] == 'T' || matrix[i][j] == 'Y') {
                if (!we_are_inside) {
                    we_are_inside = true;
                } else {
                    we_are_inside = false;
                }
            }
            if ((matrix[i][j] == 'X' || matrix[i][j] == '#') && we_are_inside) {
                return false;
            }
        }
    }
    return true;
}

bool check_noncontinouse_components(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;

    size_t i = 0;
    size_t j = 0;
    while (matrix[i][j] != '#' && matrix[i][j] != 'X') {
        if (j == width - 1) {
            j = 0;
            i++;
        } else {
            j++;
        }
        if (i == height - 1) {
            return false;
        }
    }
    spread_first_wall_character(maze, i, j);
    return are_uncontinouse_components_in_matrix(maze);
}

void maze_reset_from_T_characters(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] == 'T') {
                matrix[i][j] = '#';
            }
            if (matrix[i][j] == 'Y') {
                matrix[i][j] = 'X';
            }
        }
    }
}

enum direction direction_determinator_right(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    if (i_cor != 0) {
        if (matrix[i_cor - 1][j_cor] == '#' || matrix[i_cor - 1][j_cor] == 'X' || &matrix[i_cor - 1][j_cor] == maze->start) {
            return UP;
        }
    }
    if (j_cor != width - 1) {
        if (matrix[i_cor][j_cor + 1] == '#' || matrix[i_cor][j_cor + 1] == 'X' || &matrix[i_cor][j_cor + 1] == maze->start) {
            return RIGHT;
        }
    }
    if (i_cor != height - 1) {
        if (matrix[i_cor + 1][j_cor] == '#' || matrix[i_cor + 1][j_cor] == 'X' || &matrix[i_cor + 1][j_cor] == maze->start){
            return DOWN;
        }
    }
    return NON;
}

enum direction direction_determinator_down(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    if (j_cor != width - 1) {
        if (matrix[i_cor][j_cor + 1] == '#' || matrix[i_cor][j_cor + 1] == 'X' || &matrix[i_cor][j_cor + 1] == maze->start) {
            return RIGHT;
        }
    }
    if (i_cor != height - 1) {
        if (matrix[i_cor + 1][j_cor] == '#' || matrix[i_cor + 1][j_cor] == 'X' || &matrix[i_cor + 1][j_cor] == maze->start) {
            return DOWN;
        }
    }
    if (j_cor != 0) {
        if (matrix[i_cor][j_cor - 1] == '#' || matrix[i_cor][j_cor - 1] == 'X' || &matrix[i_cor][j_cor - 1] == maze->start) {
            return LEFT;
        }
    }
    return NON;
}

enum direction direction_determinator_left(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    size_t height = maze->hight;
    if (i_cor != height - 1) {
        if (matrix[i_cor + 1][j_cor] == '#' || matrix[i_cor + 1][j_cor] == 'X' || &matrix[i_cor + 1][j_cor] == maze->start) {
            return DOWN;
        }
    }
    if (j_cor != 0) {
        if (matrix[i_cor][j_cor - 1] == '#' || matrix[i_cor][j_cor - 1] == 'X' || &matrix[i_cor][j_cor - 1] == maze->start) {
            return LEFT;
        }
    }
    if (i_cor != 0) {
        if (matrix[i_cor - 1][j_cor] == '#' || matrix[i_cor - 1][j_cor] == 'X' || &matrix[i_cor - 1][j_cor] == maze->start) {
            return UP;
        }
    }
    return NON;
}

enum direction direction_determinator_up(struct maze *maze, size_t i_cor, size_t j_cor)
{
    char **matrix = maze->matrix;
    size_t width = maze->hight;

    if (j_cor != 0) {
        if (matrix[i_cor][j_cor - 1] == '#' || matrix[i_cor][j_cor - 1] == 'X' || &matrix[i_cor][j_cor - 1] == maze->start) {
            return LEFT;
        }
    }
    if (i_cor != 0) {
        if (matrix[i_cor - 1][j_cor] == '#' || matrix[i_cor - 1][j_cor] == 'X' || &matrix[i_cor - 1][j_cor] == maze->start) {
            return UP;
        }
    }
    if (j_cor != width - 1) {
        if (matrix[i_cor][j_cor + 1] == '#' || matrix[i_cor][j_cor + 1] == 'X' || &matrix[i_cor][j_cor + 1] == maze->start) {
            return RIGHT;
        }
    }
    return NON;
}

enum direction direction_determinator(struct maze *maze, enum direction **direction_matrix, size_t i_cor, size_t j_cor)
{
    if (direction_matrix[i_cor][j_cor] == RIGHT) {
        return direction_determinator_right(maze, i_cor, j_cor);
    }
    if (direction_matrix[i_cor][j_cor] == UP) {
        return direction_determinator_up(maze, i_cor, j_cor);
    }
    if (direction_matrix[i_cor][j_cor] == DOWN) {
        return direction_determinator_down(maze, i_cor, j_cor);
    }
    if (direction_matrix[i_cor][j_cor] == LEFT) {
        return direction_determinator_left(maze, i_cor, j_cor);
    }
    return NON;
}

bool snake_recursive(struct maze *maze, enum direction **direction_matrix ,size_t i_cor, size_t j_cor, bool just_start) {

    char **matrix = maze->matrix;
    if (&matrix[i_cor][j_cor] == maze->start && just_start == false) {
        destroy_direction_matrix(direction_matrix, maze->hight);
        return true;
    }
    just_start = false;

    if (matrix[i_cor][j_cor] == '#') {
        matrix[i_cor][j_cor] = 'T';
    }
    if (matrix[i_cor][j_cor] == 'X') {
        matrix[i_cor][j_cor] = 'Y';
    }
    enum direction next_direction = direction_determinator(maze, direction_matrix, i_cor, j_cor);

    if (next_direction == NON) {
        destroy_direction_matrix(direction_matrix, maze->hight);
        return false;
    }
    if (next_direction == RIGHT) {
        j_cor++;
    } else if (next_direction == UP) {
        i_cor--;
    } else if (next_direction == DOWN) {
        i_cor++;
    } else {
        j_cor--;
    }
    direction_matrix[i_cor][j_cor] = next_direction;
    return snake_recursive(maze, direction_matrix, i_cor, j_cor, just_start);
}

enum direction **direction_matrix_create(size_t height, size_t width)
{
    enum direction **direction_matrix = (enum direction **) malloc(height * sizeof (enum direction *));
    if (direction_matrix == NULL) {
        fprintf(stderr, "allocation fail");
        return NULL;
    }
    for (size_t i = 0; i < height; i++) {
        enum direction *line = (enum direction *) malloc(width * sizeof (enum direction));
        if (line == NULL) {
            destroy_direction_matrix(direction_matrix, i - 1);
            fprintf(stderr, "problem with allocation\n");
            return NULL;
        }
        direction_matrix[i] = line;
    }
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            direction_matrix[i][j] = NON;
        }
    }
    return direction_matrix;
}

bool snake_initialization(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;

    size_t i = 0;
    size_t j = 0;
    while (matrix[i][j] != '#' && matrix[i][j] != 'X') {
        if (j == width - 1) {
            j = 0;
            i++;
        } else {
            j++;
        }
        if (i == height - 1) {
            return false;
        }
    }
    enum direction **direction_matrix = direction_matrix_create(height, width);
    if (direction_matrix == NULL) {
        return false;
    }
    maze->start = &matrix[i][j];
    direction_matrix[i][j] = RIGHT;

    return snake_recursive(maze, direction_matrix, i, j, true);
}

bool check_valid_number_of_enteries_on_border(struct maze *maze)
{
    char **matrix = maze->matrix;
    size_t width = maze->width;
    size_t height = maze->hight;
    size_t num_of_x_on_border = 0;
    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            if (matrix[i][j] == 'Y') {
                num_of_x_on_border++;
            }
        }
    }
    if (num_of_x_on_border == 2) {
        return true;
    } else {
        return false;
    }
}

bool check_border_of_maze(struct maze *maze)
{
    if (!snake_initialization(maze)) {
        return false;
    }
    if (!check_valid_number_of_enteries_on_border(maze)) {
        return false;
    }
    return true;
}
