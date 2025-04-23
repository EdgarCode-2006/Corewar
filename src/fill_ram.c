/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** fill_ram.c
*/

#include "protos.h"
#include "my.h"

static int load_ram(vm_t *vm, size_t div)
{
    int champ_index = 0;

    for (int i = 0; i < MEM_SIZE; i += div) {
        fseek(vm->champions[champ_index].file, HEADER_LENGTH, SEEK_SET);
        if (fread(&vm->ram[i], vm->champions[champ_index].prog_size, 1,
                vm->champions[champ_index].file) != 1) {
            return FAILURE;
        }
        champ_index += 1;
    }
    return SUCCESS;
}

int fill_ram(vm_t *vm)
{
    size_t div = 0;

    if (!vm)
        return FAILURE;
    div = MEM_SIZE / vm->champions_number;
    if (load_ram(vm, div) == FAILURE)
        return FAILURE;
    return SUCCESS;
}
