/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** fill_ram.c
*/

#include "protos.h"
#include "my.h"

static int loop_around(vm_t *vm, int i, size_t start_pos)
{
    size_t overflow = (start_pos + vm->champions[i].prog_size) - MEM_SIZE;
    size_t first_chunk_size = vm->champions[i].prog_size - overflow;

    if (fread(&vm->ram[start_pos], first_chunk_size,
        1, vm->champions[i].file) != 1)
        return FAILURE;
    if (overflow > 0) {
        if (fread(&vm->ram[0], overflow, 1, vm->champions[i].file) != 1)
            return FAILURE;
    }
    return SUCCESS;
}

static int set_ram(vm_t *vm, int i, size_t div)
{
    size_t start_pos = 0;
    size_t end_pos = 0;

    if (!vm || !vm->champions[i].file)
        return FAILURE;
    start_pos = (!vm->champions[i].pc) ? (i * div) : vm->champions[i].pc;
    end_pos = start_pos + vm->champions[i].prog_size;
    if (end_pos > MEM_SIZE)
        return loop_around(vm, i, start_pos);
    if (fread(&vm->ram[start_pos], vm->champions[i].prog_size,
        1, vm->champions[i].file) != 1)
        return FAILURE;
    vm->champions[i].pc = start_pos;
    return SUCCESS;
}

static int load_ram(vm_t *vm, size_t div)
{
    size_t addr_index = 0;

    for (int i = 0; i < vm->champions_number; i++) {
        fseek(vm->champions[i].file, HEADER_LENGTH, SEEK_SET);
        if (set_ram(vm, i, div) == FAILURE)
            return FAILURE;
    }
    return SUCCESS;
}

int fill_ram(vm_t *vm)
{
    size_t div = 0;

    if (!vm || !vm->champions)
        return FAILURE;
    div = MEM_SIZE / vm->champions_number;
    if (load_ram(vm, div) == FAILURE)
        return FAILURE;
    return SUCCESS;
}
