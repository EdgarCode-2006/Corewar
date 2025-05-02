/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** add_champions.c
*/

#include "macros.h"
#include "protos.h"
#include <stdlib.h>
#include "my.h"
#include <unistd.h>

static char *get_name(FILE *file)
{
    char name[PROG_NAME_LENGTH + 1] = {0};
    uint32_t magic_num = 0;

    fread(&magic_num, 4, 1, file);
    magic_num = swap_uint32(magic_num);
    if (magic_num != COREWAR_EXEC_MAGIC)
        return NULL;
    fseek(file, 4, SEEK_SET);
    if (fread(name, 1, PROG_NAME_LENGTH, file) != PROG_NAME_LENGTH)
        return NULL;
    return my_strdup(name);
}

static int init_credentials(vm_t *vm, FILE *file)
{
    vm->champions[vm->champions_number - 1].name = get_name(file);
    if (!vm->champions[vm->champions_number - 1].name)
        return FAILURE;
    vm->champions[vm->champions_number - 1].comment = get_comment(file);
    if (!vm->champions[vm->champions_number - 1].comment)
        return FAILURE;
    vm->champions[vm->champions_number - 1].prog_size = get_prog_size(file,
        vm->champions[vm->champions_number - 1].name);
    if (vm->champions[vm->champions_number - 1].prog_size == 0)
        return FAILURE;
    vm->champions[vm->champions_number - 1].file = file;
    vm->champions[vm->champions_number - 1].wait_cycles = 0;
    vm->champions[vm->champions_number - 1].last_live = 0;
    vm->champions[vm->champions_number - 1].carry = false;
    vm->champions[vm->champions_number - 1].alive = true;
    vm->champions[vm->champions_number - 1].children = NULL;
    vm->champions[vm->champions_number - 1].next = NULL;
    for (size_t i = 0; i < REG_NUMBER; i++)
        vm->champions[vm->champions_number - 1].reg[i] = 0;
    return SUCCESS;
}

static int compare_pc(vm_t *vm, size_t pc, size_t j)
{
    for (size_t i = 0; i < vm->champions_number - 1; i++) {
        if (i == j)
            continue;
        if (vm->champions[j].index == vm->champions[i].index) {
            write(2, "Invalid champion index.\n", 24);
            return FAILURE;
        }
        if (!vm->champions[i].pc)
            continue;
        if (pc >= vm->champions[i].pc &&
            pc <= vm->champions[i].pc + vm->champions[i].prog_size) {
            write(2, "Invalid champions posision.\n", 28);
            return FAILURE;
        }
    }
    return SUCCESS;
}

static size_t find_new_index(vm_t *vm)
{
    size_t new_val = 1;

    for (size_t i = 0; i < vm->champions_number; i++) {
        if (vm->champions[i].index == new_val)
            new_val += 1;
    }
    return new_val;
}

static void compare_index(size_t index, size_t j, vm_t *vm)
{
    for (size_t i = 0; i < vm->champions_number; i++) {
        if (i == j)
            continue;
        if (index == vm->champions[i].index) {
            vm->champions[j].index = find_new_index(vm);
            break;
        }
    }
}

static int check_addr(vm_t *vm)
{
    for (size_t i = 0; i < vm->champions_number; i++) {
        if (compare_pc(vm, vm->champions[i].pc, i) == FAILURE)
            return FAILURE;
        compare_index(vm->champions[i].index, i, vm);
    }
    return SUCCESS;
}

static void init_flag_champ(vm_t *vm)
{
    int new_index = vm->champions_number;
    size_t addr = 0;

    if (vm->flags.n_flag > 0) {
        new_index = vm->flags.n_flag;
        vm->flags.n_flag = 0;
    }
    vm->champions[vm->champions_number - 1].index = new_index;
    addr = (vm->flags.a_flag % MEM_SIZE);
    vm->champions[vm->champions_number - 1].pc = addr;
    vm->champions[vm->champions_number - 1].address = addr;
    vm->flags.a_flag = 0;
}

static int add_a_champ(vm_t *vm, FILE *file)
{
    champion_t *new_champions = NULL;
    size_t new_size = 0;

    if (!vm || !file)
        return FAILURE;
    new_size = vm->champions_number + 1;
    new_champions = realloc(vm->champions, new_size * sizeof(champion_t));
    if (!new_champions)
        return FAILURE;
    vm->champions = new_champions;
    vm->champions_number = new_size;
    init_flag_champ(vm);
    if (check_addr(vm) == FAILURE) {
        vm->champions[vm->champions_number - 1].comment = NULL;
        vm->champions[vm->champions_number - 1].name = NULL;
        vm->champions[vm->champions_number - 1].file = NULL;
        return FAILURE;
    }
    return init_credentials(vm, file);
}

int add_champions(vm_t *vm, FILE *file)
{
    int result = 0;

    if (!vm || !file)
        return FAILURE;
    result = add_a_champ(vm, file);
    return result;
}
