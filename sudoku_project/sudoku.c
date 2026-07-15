#include "sudoku.h"


const int upper_bound = 0x51;
const int row_size = 0x19;
const int empty_value = 0x1FF;
const int ascii_value_dot = 0x2E;
const unsigned int load_failed = 0x400;


/* ************************************************************** *
 *               Functions required by assignment                 *
 * ************************************************************** */

bool is_valid_fill(unsigned int number)
{
    if (number > 0 && ((number & (number - 1)) == 0) && number < 512) {
        return true;
    }
    return false;
}

unsigned int row_bitset(unsigned int already_taken, unsigned int cell_value)
{
    if (is_valid_fill(cell_value)) {
        already_taken = already_taken | cell_value;
    }
    return already_taken;
}

bool eliminate_row(unsigned int sudoku[9][9], int row_index)
{
    unsigned int already_taken = 0;
    bool change = false;
    for (int i = 0; i < 9; i++) {
        already_taken = row_bitset(already_taken, sudoku[row_index][i]);
    }
    for (int i = 0; i < 9; i++) {
        if (!is_valid_fill(sudoku[row_index][i])) {
            if (sudoku[row_index][i] != (sudoku[row_index][i] & (~already_taken))) {
                sudoku[row_index][i] &= ~already_taken;
                change = true;
            }
        }
    }
    return change;
}

bool eliminate_col(unsigned int sudoku[9][9], int col_index)
{
    unsigned int already_taken = 0;
    bool change = false;
    for (int i = 0; i < 9; i++) {
        if (is_valid_fill(sudoku[i][col_index])) {
            already_taken = already_taken | sudoku[i][col_index];
        }
    }
    for (int i = 0; i < 9; i++) {
        if (!is_valid_fill(sudoku[i][col_index])) {
            if (sudoku[i][col_index] != (sudoku[i][col_index] & (~already_taken))) {
                sudoku[i][col_index] &= ~already_taken;
                change = true;
            }
        }
    }
    return change;
}

bool eliminate_box(unsigned int sudoku[9][9], int row_index, int col_index)
{
    unsigned int already_taken = 0;
    bool change = false;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (is_valid_fill(sudoku[row_index + i][col_index + j])) {
                already_taken = already_taken | sudoku[row_index + i][col_index + j];
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (!is_valid_fill(sudoku[row_index + i][col_index + j])) {
                if (sudoku[row_index + i][col_index + j] != (sudoku[row_index + i][col_index + j] & (~already_taken))) {
                    sudoku[row_index + i][col_index + j] &= ~already_taken;
                    change = true;
                }
            }
        }
    }
    return change;
}

bool needs_solving(unsigned int sudoku[9][9])
{
    for (int i = 0; i < upper_bound; i++) {
        if (!is_valid_fill(sudoku[i / 9][i % 9])){
            return true;
        }
    }
    return false;
}

bool is_valid_row(unsigned int sudoku[9][9], int row_index)
{
    unsigned int row_value = 0;
    for (int i = 0; i < 9; i++) {
        if (is_valid_fill(sudoku[row_index][i])) {
            unsigned int new_row_value = row_value | sudoku[row_index][i];
            if (new_row_value == row_value) {
                return false;
            }
            row_value = new_row_value;
        }
    }
    return true;
}

bool is_valid_col(unsigned int sudoku[9][9], int col_index)
{
    unsigned int col_value = 0;
    for (int i = 0; i < 9; i++) {
        if (is_valid_fill(sudoku[i][col_index])) {
            unsigned int new_col_value = col_value | sudoku[i][col_index];
            if (new_col_value == col_value) {
                return false;
            }
            col_value = new_col_value;
        }
    }
    return true;
}

bool is_valid_box(unsigned int sudoku[9][9], int box_row_index, int box_col_index)
{
    unsigned int box_value = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int row_index = 3 * box_row_index + i;
            int col_index = 3 * box_col_index + j;
            if (is_valid_fill(sudoku[row_index][col_index])) {
                unsigned int new_box_value = box_value | sudoku[row_index][col_index];
                if (new_box_value == box_value) {
                    return false;
                }
                box_value = new_box_value;
            }
        }
    }
    return true;
}

bool rows_check(unsigned int sudoku[9][9])
{
    for (int i = 0; i < 9; i++) {
        if (!is_valid_row(sudoku, i)) {
            return false;
        }
    }
    return true;
}

bool cols_check (unsigned int sudoku[9][9])
{
    for (int i = 0; i < 9; i++) {
        if (!is_valid_col(sudoku, i)) {
            return false;
        }
    }
    return true;
}

bool boxes_check (unsigned int sudoku[9][9])
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (!is_valid_box(sudoku, i, j)) {
                return false;
            }
        }
    }
    return true;
}

bool is_possible_to_fill(unsigned int sudoku[9][9]) {
    for (int i = 0; i < upper_bound; i++) {
        if (sudoku[i / 9][ i % 9] == 0) {
            return false;
        }
    }
    return true;
}

bool is_valid(unsigned int sudoku[9][9])
{
    return rows_check(sudoku) && cols_check(sudoku) && boxes_check(sudoku) && is_possible_to_fill(sudoku);
}

bool solve(unsigned int sudoku[9][9])
{
    if (!is_valid(sudoku)) {
        return false;
    }
    int changes = 1;
    while (changes > 0) {
        changes = 0;
        for (int i = 0; i < 9; i++) {
            if (eliminate_row(sudoku, i)) {
                changes++;
            }
        }

        for (int i = 0; i < 9; i++) {
            if (eliminate_col(sudoku, i)) {
                changes++;
            }
        }

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (eliminate_box(sudoku, i * 3, j * 3)) {
                    changes++;
                }
            }
        }
        if (!is_valid(sudoku)) {
            changes = 0;
        }
    }
    return is_valid(sudoku) && !(needs_solving(sudoku));
}


bool special_row_check(char first_letter)
{
    if (first_letter != '+'){
        return false;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 7; j++) {
            if (getchar() != '=') {
                return false;
            }
        }
        if (getchar() != '+'){
            return false;
        }
    }
    return true;
}

unsigned int decimal_to_bianry(int decimal_number)
{
    unsigned int value = 0;
    if (decimal_number < '0' || decimal_number > '9') {
        return load_failed;
    }
    if (decimal_number != '0') {
        value = 1 << (decimal_number - '1');
    } else {
        value = empty_value;
    }
    return value;
}

bool load_row(unsigned int sudoku[9][9], int row_index)
{
    int col_index = 0;
    for (int i = 0; i < row_size; i++) {
        int character = getchar();
        if (i % 2 == 1 && character != ' ') {
            return false;
        }
        if (i % 8 == 0 && character != '|') {
            return false;
        }
        if (i % 2 == 0 && i % 8 != 0) {
            if (decimal_to_bianry(character) == load_failed) {
                if (character == ascii_value_dot) {
                    sudoku[row_index][col_index] = empty_value;
                } else {
                    return false;
                }
            } else {
                sudoku[row_index][col_index] = decimal_to_bianry(character);
            }
            col_index++;
        }
    }
    return true;
}

bool load_ascii_grid (unsigned int sudoku[9][9])
{
    if (!special_row_check('+')) {
        return false;
    }

    int row_index = 0;
    for (int i = 0; i < 12; i++) {
        if (i == 3 || i == 7 || i == 11) {
            if (getchar() != '\n') {
                return false;
            }
            int next_letter = getchar();
            if (!special_row_check(next_letter)){
                return false;
            }
        } else {
            if (getchar() != '\n') {
                return false;
            }
            if (!load_row(sudoku, row_index)) {
                return false;
            }
            ++row_index;
        }
    }
    if (getchar() != '\n') {
        return false;
    }
    return true;
}



bool load(unsigned int sudoku[9][9])
{
    int first_letter = getchar();
    if (first_letter == '+') {
        if (!load_ascii_grid(sudoku)) {
            fprintf(stderr, "LOAD ERROR");
            return false;
        }
    } else {
        int next_letter = first_letter;
        for (int i = 0; i < upper_bound; i++) {

            if (decimal_to_bianry(next_letter) == load_failed) {
                fprintf(stderr, "LOAD ERROR");
                return false;
            }
            sudoku[i / 9][i % 9] = decimal_to_bianry(next_letter);
            next_letter = getchar();
        }
    }
    return true;
}

void print(unsigned int sudoku[9][9])
{
    for (int i = 0; i < 9; ++i) {
        if (i % 3 == 0) {
            printf("+=======+=======+=======+\n");
        }
        printf("| ");
        for (int j = 0; j < 9; ++j) {
            if (j % 3 == 0 && j != 0) {
                printf("| ");
            }
            unsigned int binary_representation = sudoku[i][j];
            if (is_valid_fill(binary_representation)) {
                int decimal_representation = 0;
                while (binary_representation > 0) {
                    ++decimal_representation;
                    binary_representation >>= 1;
                }
                if (decimal_representation == 0) {
                    printf(". ");
                } else {
                    printf("%d ", decimal_representation);
                }
            } else {
                if (sudoku[i][j] == 0) {
                    printf("! ");
                } else {
                    printf(". ");
                }
            }
        }
        printf("|\n");
    }
    printf("+=======+=======+=======+\n");
}

/* ************************************************************** *
 *                              Bonus                             *
 * ************************************************************** */

#ifdef BONUS_GENERATE
void generate(unsigned int sudoku[9][9])
{
    return; // todo
}
#endif

#ifdef BONUS_GENERIC_SOLVE
bool generic_solve(unsigned int sudoku[9][9])
{
    return false; // todo
}
#endif

/* ************************************************************** *
 *                 Adwised auxiliary functionns                   *
 * ************************************************************** */

/* TODO: comment-out #if 0 and correspoding endif to implement */

#if 0
/**
 * @brief Compute the bitset of all done numbers in the box.
 *
 * You might like a similar function for row and for column.
 *
 * @param sudoku 2D array of digit bitsets
 * @param row_index of the top most row in box, one of 0, 3, 6
 * @param col_index of the left most column in box, one of 0, 3, 6
 */
static int box_bitset(unsigned int sudoku[9][9], int row_index, int col_index) {
    return 0;
}

/**
 * @brief Add number into bit set
 *
 * This function encapsulates a bit ands, ors and whatever
 * other bint operations, that would flood the toplevel code
 * with implementation details.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param number    to be added to the set
 *
 * @return          new value of the cell with the number included
 */
static unsigned int bitset_add(unsigned int original, int number) {
    return 0;
}

/**
 * @brief  Drop number from bit set.
 *
 * For detailed description, see bitset_add.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param number    to be dropped from the set
 *
 * @return          new value of the cell without the number included
 */
static unsigned int bitset_drop(unsigned int original, int number) {
    return 0;
}

/**
 * @brief  Check whether given number is present in the set.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param query     number which should be checked for presence
 *
 * @return          true if set, false otherwise
 */
static bool bitset_is_set(unsigned int original, int query) {
	return false;
}

/**
 * @brief  Check whether given cell has a unique value assigned.
 *
 * @param original  bitset to check for single vs. multiple values.
 *
 * @return          true if set, false otherwise
 */
static bool bitset_is_unique(unsigned int original) {
	return false;
}

/**
 * @brief Return next number present in bit set.
 *
 * This function encapsulates a bit ands, ors and whatever
 * other bint operations, that would flood the toplevel code
 * with implementation details.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param previous  last known number present, 0 for start
 *
 * @return          * next (higher) number than argument if such
                    such is present.
 *                  * -1 otherwise
 *
 * @note The value previous might not be in the bitset
 */
static int bitset_next(unsigned int bitset, int previous) {
    return 0;
}

#endif // if 0
