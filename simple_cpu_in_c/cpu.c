#include <assert.h>
#include "cpu.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//MY CONSTANTS
const int32_t END_OF_FILE = -5000;
const int32_t INVALID_LENGTH = -6000;
const size_t NUM_OF_CELLS_IN_BLOC = 1024;

/*
 * DECLARATION OF CPU
 */
struct cpu {
    int32_t registers[4];
    enum cpu_status status;
    int32_t curr_stack_size;
    int32_t next_instruction;
    int32_t *pEmulated_program;
    int32_t *pStack_beginning;
    int32_t *pStack_end;
};

/*
 * INITIAL ALLOCATION OF MEMORY OF SIZE 4kib
 */
static int32_t* alloc_memory (void)
{
    int32_t *memory = (int32_t*) malloc(NUM_OF_CELLS_IN_BLOC * sizeof(int32_t));
    if (memory == NULL) {
        fprintf(stderr, "Error with malloc, first memory initialization");
    } else {
        memset(memory, 0, NUM_OF_CELLS_IN_BLOC * sizeof(int32_t));
    }
    return memory;
}

/*
 * READS 4 BYTES FROM *FILE AND SAVES IT TO INT32_T
 */
static int32_t read_int32_t (FILE *program) {
    assert(program != NULL);
    int instructions[4];
    for (int i = 0; i < 4; i++) {
        int byte = fgetc(program);

        if (byte == EOF && i == 0) {
            return END_OF_FILE;
        }
        if (byte == EOF && i > 0) {
            return INVALID_LENGTH;
        }
        instructions[i] = byte;
    }
    int32_t cell = 0;
    for (int i = 3; i >= 0; i--) {
        cell = (cell << 8) | instructions[i];
    }
    return cell;
}

/*
 * REALLOCATES A MEMORY
 */

int32_t *realloc_memory (int32_t *memory, size_t num_of_cells)
{
    int32_t *tmp_memory = (int32_t*) realloc(memory, num_of_cells * sizeof(int32_t));
    if (tmp_memory == NULL) {
        free(memory);
        fprintf(stderr, "PROBLEM WITH REALLOCATION FOR STACK");
    }
    return tmp_memory;
}

/*
 * CREATES MEMORY, RETURNS *MEMORY
 */
int32_t* cpu_create_memory(FILE *program, size_t stack_capacity, int32_t **stack_bottom)
{
    assert(program != NULL);
    assert(stack_bottom != NULL);

    int32_t *memory = alloc_memory();
    if (memory == NULL) {
        fprintf(stderr, "PROBLEM WITH ALLOC");
        return NULL;
    }
    size_t num_of_cells = NUM_OF_CELLS_IN_BLOC;
    while (num_of_cells < stack_capacity) {
        num_of_cells += NUM_OF_CELLS_IN_BLOC;
        memory = realloc_memory(memory, num_of_cells);
        if (memory == NULL) {
            return NULL;
        }
    }

    memset(memory, 0, num_of_cells * sizeof(int32_t));
    *stack_bottom = memory + num_of_cells - 1;
    int32_t instruction;
    int32_t instruction_index = 0;

    while ((instruction = read_int32_t(program)) != END_OF_FILE) {
        if (instruction == INVALID_LENGTH) {
            fprintf(stderr, "invalid length input\n");
            free(memory);
            return NULL;
        }

        if ((instruction_index + stack_capacity) >= num_of_cells) {
            num_of_cells += NUM_OF_CELLS_IN_BLOC;
            memory = realloc_memory(memory, num_of_cells);
            if (memory == NULL) {
                return NULL;
            }
            for (size_t i = 0; i < NUM_OF_CELLS_IN_BLOC; i++) {
                memory[num_of_cells - NUM_OF_CELLS_IN_BLOC + i] = 0;
            }
            *stack_bottom = &memory[num_of_cells - 1];
        }
        memory[instruction_index] = instruction;
        instruction_index++;
    }

    return memory;
}

/*
 *CREATES CPU FROM MEMORY, FROM PREVIOUS FUNCTION
 */
struct cpu *cpu_create(int32_t *memory, int32_t *stack_bottom, size_t stack_capacity)
{
    assert(memory != NULL);
    assert(stack_bottom != NULL);

    struct cpu *new_cpu = malloc(sizeof(struct cpu));
    if (new_cpu == NULL) {
        fprintf(stderr, "ERROR WITH ALLOCATION OF CPU");
        return NULL;
    }
    new_cpu->registers[REGISTER_A] = 0;
    new_cpu->registers[REGISTER_B] = 0;
    new_cpu->registers[REGISTER_C] = 0;
    new_cpu->registers[REGISTER_D] = 0;
    new_cpu->status = CPU_OK;
    new_cpu->next_instruction = 0;
    new_cpu->curr_stack_size = 0;
    new_cpu->pEmulated_program = memory;
    new_cpu->pStack_beginning = stack_bottom - stack_capacity;
    new_cpu->pStack_end = stack_bottom;
    return new_cpu;
}

/*
 * RETURNS VALUE IN REGISTER REG
 */
int32_t cpu_get_register(struct cpu *cpu, enum cpu_register reg)
{
    assert(cpu != NULL);
    assert(reg == REGISTER_A || reg == REGISTER_B || reg == REGISTER_C || reg == REGISTER_D);
    return cpu->registers[reg];
}

/*
 * STORES VALUE NUM INTO REGISTER REG
 */
void cpu_set_register(struct cpu *cpu, enum cpu_register reg, int32_t value)
{
    assert(cpu != NULL);
    assert(reg == REGISTER_A || reg == REGISTER_B || reg == REGISTER_C || reg == REGISTER_D);
    cpu->registers[reg] = value;
}

/*
 * RETURNS CURRENT CPU STATUS
 */
enum cpu_status cpu_get_status(struct cpu *cpu)
{
    assert(cpu != NULL);
    return cpu->status;
}

/*
 * RETURNS CURRENT STACK SIZE
 */

int32_t cpu_get_stack_size(struct cpu *cpu)
{
    assert(cpu != NULL);
    return cpu->curr_stack_size;
}

/*
 * DESTROYS CPU, SETS VALUES TO NULLs AND ZEROs, DEALLOCATES *MEMORY
 */
void cpu_destroy(struct cpu *cpu)
{
    assert(cpu != NULL);
    cpu->registers[REGISTER_A] = 0;
    cpu->registers[REGISTER_B] = 0;
    cpu->registers[REGISTER_C] = 0;
    cpu->registers[REGISTER_D] = 0;
    cpu->curr_stack_size = 0;
    cpu->pStack_beginning = NULL;
    cpu->pStack_end = NULL;
    free(cpu->pEmulated_program);
    cpu->pEmulated_program = NULL;
}

/*
 * RESETS CPU VALUES TO ZEROs, SETS CPU STATUS TO CPU_OK
 */
void cpu_reset(struct cpu *cpu)
{
    assert(cpu != NULL);

    cpu->registers[REGISTER_A] = 0;
    cpu->registers[REGISTER_B] = 0;
    cpu->registers[REGISTER_C] = 0;
    cpu->registers[REGISTER_D] = 0;
    cpu->status = CPU_OK;
    cpu->curr_stack_size = 0;

    int32_t *cpu_nullator = cpu->pEmulated_program;
    while (cpu_nullator != cpu->pStack_end + 1) {
        *cpu_nullator = 0;
        cpu_nullator++;
    }
}

/*
 * MY FUNCTIONS:
 *
 * maximum_stack_size - returns maximum possible stack size
 * memory_size - returns maxim possible memory size (to hold instructions)
 * is_next_instruction_valid_index - checks whether cpu.next_instruction is not under 0 or in stack
 * is_number_valid_instruction - checks whether given number represents valid instruction code, e.i. 0 - 18
 * is_number_valid_register - checks whether cpu.next_instruction is valid register representation
 * is_next_valid_register - increments next_instruction and checks whether it represents register
 */
static int32_t maximum_stack_size (struct cpu *cpu)
{
    assert(cpu != NULL);
    return cpu->pStack_end - cpu->pStack_beginning;
}

static int32_t memory_size(struct cpu *cpu)
{
    assert(cpu != NULL);
    int32_t memory_size = 1;
    int32_t *pMemory_size = cpu->pEmulated_program;
    while (pMemory_size != cpu->pStack_beginning) {
        memory_size++;
        pMemory_size++;
    }
    return memory_size;
}

static bool is_next_instruction_valid_index (struct cpu *cpu)
{
    assert(cpu != NULL);
    if ((cpu->next_instruction < memory_size(cpu)) && cpu->next_instruction >= 0) {
        return true;
    }
    cpu->status = CPU_INVALID_ADDRESS;
    return false;
}

static bool is_number_valid_instruction (struct cpu *cpu)
{
    assert(cpu != NULL);
    int32_t number = cpu->pEmulated_program[cpu->next_instruction];
    if (number >= 0 && number <= 18) {
        return true;
    }
    cpu->status = CPU_ILLEGAL_INSTRUCTION;
    return false;
}

static bool is_number_valid_register (struct cpu *cpu)
{
    assert(cpu != NULL);

    int32_t number = cpu->pEmulated_program[cpu->next_instruction];
    if (number == 0 || number == 1 || number == 2 || number == 3) {
        return true;
    }
    cpu->status = CPU_ILLEGAL_OPERAND;
    return false;
}

static bool is_next_valid_register (struct cpu *cpu)
{
    cpu->next_instruction++;
    if (!is_next_instruction_valid_index(cpu)) {
        return false;
    }
    if (!is_number_valid_register(cpu)) {
        cpu->status = CPU_ILLEGAL_OPERAND;
        return false;
    }
    return true;
}

/*
 * FUNCTIONS OF INSTRUCTIONS:
 * SEE DESCRIPTION OF EACH IN TASK
 */

static bool nop (struct cpu *cpu)
{
    assert(cpu != NULL);
    return true;
}

static bool halt (struct cpu *cpu)
{
    assert(cpu != NULL);
    cpu->status = CPU_HALTED;
    return false;
}

static bool add_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->registers[REGISTER_A] += cpu_get_register(cpu, reg);
    return true;
}

static bool sub_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->registers[REGISTER_A] -= cpu_get_register(cpu, reg);
    return true;
}

static bool mul_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->registers[REGISTER_A] *= cpu_get_register(cpu, reg);
    return true;
}

static bool div_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    if (cpu_get_register(cpu, reg) == 0) {
        cpu->status = CPU_DIV_BY_ZERO;
        return false;
    }
    cpu->registers[REGISTER_A] /= cpu_get_register(cpu, reg);
    return true;
}

static bool inc_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->registers[reg]++;
    return true;
}

static bool dec_reg (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->registers[reg]--;
    return true;
}

static bool loop_index (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (cpu->registers[REGISTER_C] == 0) {
        cpu->next_instruction++;
        cpu->next_instruction++;
        return true;
    }

    cpu->next_instruction++;
    if (!is_next_instruction_valid_index(cpu)) {
        cpu->status = CPU_INVALID_ADDRESS;
        return false;
    }
    cpu->next_instruction = cpu->pEmulated_program[cpu->next_instruction];
    return true;
}

static bool movr_reg_num (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->next_instruction++;
    if (!is_next_instruction_valid_index(cpu)) {
        cpu->status = CPU_INVALID_ADDRESS;
        return false;
    }
    cpu->registers[reg] = cpu->pEmulated_program[cpu->next_instruction];
    return true;
}

static bool load_reg_num (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];

    cpu->next_instruction++;
    if (!is_next_instruction_valid_index(cpu)) {
        cpu->status = CPU_INVALID_ADDRESS;
        return false;
    }
    int32_t num = cpu->pEmulated_program[cpu->next_instruction];

    if (cpu->curr_stack_size == 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }
    int32_t stack_index = num + cpu->registers[REGISTER_D];

    if (cpu->curr_stack_size <= stack_index || stack_index < 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }

    cpu->registers[reg] = *(cpu->pStack_end - cpu->curr_stack_size + 1 + (num + cpu->registers[REGISTER_D]));
    return true;
}

static bool store_reg_num (struct cpu *cpu)
{
    assert(cpu != NULL);
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    cpu->next_instruction++;
    if (!is_next_instruction_valid_index(cpu)) {
        cpu->status = CPU_INVALID_ADDRESS;
        return false;
    }
    int32_t num = cpu->pEmulated_program[cpu->next_instruction];

    if (cpu->curr_stack_size == 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }
    int32_t stack_index = num + cpu->registers[REGISTER_D];
    if (cpu->curr_stack_size <= stack_index || stack_index < 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }

    if (maximum_stack_size(cpu) < stack_index) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }

    *(cpu->pStack_end - cpu->curr_stack_size + 1 + (num + cpu->registers[REGISTER_D])) = cpu->registers[reg];
    return true;
}

static bool in_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];

    int32_t input_number;
    if (scanf("%d", &input_number) == 1) {
        cpu->registers[reg] = input_number;
    } else if (feof(stdin) == 1){
        cpu->registers[REGISTER_C] = 0;
        cpu->registers[reg] = -1;
    } else {
        cpu->status = CPU_IO_ERROR;
        return false;
    }
    return true;
}

static bool get_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    int input_number = getchar();
    if (input_number != EOF) {
        cpu->registers[reg] = input_number;
    } else if (feof(stdin)) {
        cpu->registers[REGISTER_C] = 0;
        cpu->registers[reg] = -1;
    } else {
        cpu->status = CPU_IO_ERROR;
        return false;
    }
    return true;
}

static bool out_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    printf("%d", cpu_get_register(cpu, reg));
    return true;
}

static bool put_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    int32_t value_in_reg = cpu_get_register(cpu, reg);
    if (value_in_reg >= 0 && value_in_reg < 256) {
        printf("%c", value_in_reg);
    } else {
        cpu->status = CPU_ILLEGAL_OPERAND;
        return false;
    }
    return true;
}

static bool swap_reg_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }

    enum cpu_register reg_1 = cpu->pEmulated_program[cpu->next_instruction];
    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg_2 = cpu->pEmulated_program[cpu->next_instruction];
    int32_t reg_1_value = cpu->registers[reg_1];
    cpu->registers[reg_1] = cpu->registers[reg_2];
    cpu->registers[reg_2] = reg_1_value;
    return true;
}

static bool push_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];

    if (cpu_get_stack_size(cpu) >= maximum_stack_size(cpu)) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }
    int32_t *stack_next_place = (cpu->pStack_end - (cpu_get_stack_size(cpu)));
    *(stack_next_place) = cpu->registers[reg];
    cpu->curr_stack_size++;
    return true;
}

static bool pop_reg (struct cpu *cpu)
{
    assert(cpu != NULL);

    if (!is_next_valid_register(cpu)) {
        return false;
    }
    enum cpu_register reg = cpu->pEmulated_program[cpu->next_instruction];
    if (cpu->curr_stack_size == 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }
    if (maximum_stack_size(cpu) == 0) {
        cpu->status = CPU_INVALID_STACK_OPERATION;
        return false;
    }

    cpu->registers[reg] = *(cpu->pStack_end - cpu->curr_stack_size + 1);
    cpu->curr_stack_size--;
    return true;
}

typedef bool (*cpu_function)(struct cpu *);

/*
 * CREATES AN ARRAY OF INSTRUCTIONS, CALLS IT IF NEXT_INSTRUCTION IS IN INSTRUCTIONS MEMORY
 * IF GIVEN INSTRUCTIONS FAILS, RETURNS 0; OTHERWISE 1
 */
int cpu_step(struct cpu *cpu){
    assert(cpu != NULL);
    cpu_function functions[19] = {
            nop,
            halt,
            add_reg,
            sub_reg,
            mul_reg,
            div_reg,
            inc_reg,
            dec_reg,
            loop_index,
            movr_reg_num,
            load_reg_num,
            store_reg_num,
            in_reg,
            get_reg,
            out_reg,
            put_reg,
            swap_reg_reg,
            push_reg,
            pop_reg
    };
    if (!is_next_instruction_valid_index(cpu)) {
        fprintf(stderr, "index out of range");
        return 0;
    }
    if (!is_number_valid_instruction(cpu)) {
        fprintf(stderr, "invalid instruction code");
        return 0;
    }

    if (cpu->status != CPU_OK) {
        return 0;
    }

    int32_t instruction_index = cpu->pEmulated_program[cpu->next_instruction];
    bool success_instruction_run = functions[instruction_index](cpu);
    if (instruction_index != 8) { //8 = loop, we dont need to increment instruction index
        cpu->next_instruction++;
    }

    if (success_instruction_run) {
        return 1;
    }
    return 0;
}

/*
 * DOES GIVEN NUMBER OF STEPS, RETURNS HOW MANY STEPS WERE DONE,
 * IF INSTRUCTION WITH "INDEX" FAILS, RETURNS "-INDEX"
 */
long long cpu_run(struct cpu *cpu, size_t steps) {
    assert(cpu != NULL);
    if(cpu->status != CPU_OK) {
        return 0;
    }
    for (size_t i = 1; i <= steps; i++) {

        if (cpu_step(cpu) == 0){
            if (cpu->status == CPU_HALTED) {
                return (long long) i;
            }
            return (long long) -i;
        }
    }
    return (long long)steps;
}




