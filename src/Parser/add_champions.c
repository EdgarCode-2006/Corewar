/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** add_champions.c
*/

#include "protos.h"
#include <stdlib.h>
#include "my.h"

static char *get_name(FILE **file)
{
    char name[PROG_NAME_LENGTH + 1] = {0};
    uint32_t magic_num = 0;

    fread(&magic_num, 4, 1, (*file));
    magic_num = swap_uint32(magic_num);
    if (magic_num != COREWAR_EXEC_MAGIC)
        return NULL;
    fseek((*file), 4, SEEK_SET);
    if (fread(name, 1, PROG_NAME_LENGTH, (*file)) != PROG_NAME_LENGTH) {
        perror("Failed to read name");
        return NULL;
    }
    name[PROG_NAME_LENGTH] = '\0';
    fseek((*file), PROG_NAME_LENGTH, SEEK_SET);
    return my_strdup(name);
}

static int init_champ(vm_t *vm, FILE *file, champion_t *new_champ)
{
    vm->champions[vm->champions_number - 1].name = get_name(&file);
    if (!vm->champions[vm->champions_number - 1].name)
        return FAILURE;
    vm->champions[vm->champions_number - 1].comment = get_comment(file);
    if (vm->champions[vm->champions_number - 1].comment == NULL)
        return FAILURE;
    vm->champions[vm->champions_number - 1].prog_size = get_prog_size(file);
    if (vm->champions[vm->champions_number - 1].prog_size == -1)
        return FAILURE;
    vm->champions[vm->champions_number - 1].file = file;
    vm->champions[vm->champions_number - 1].pc = 0;
    return SUCCESS;
}

static int add_a_champ(vm_t *vm, FILE *file)
{
    champion_t *new_champions = NULL;
    size_t new_size = 0;
    champion_t *new_champ = NULL;

    if (!vm || !file)
        return FAILURE;
    new_size = vm->champions_number + 1;
    new_champions = realloc(vm->champions, new_size * sizeof(champion_t));
    if (!new_champions)
        return FAILURE;
    vm->champions = new_champions;
    vm->champions_number = new_size;
    return init_champ(vm, file, vm->champions);
}

int add_champions(vm_t *vm, FILE *file)
{
    if (!vm || !file)
        return FAILURE;
    return add_a_champ(vm, file);
}
