/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** fill_ram.c
*/

#include "protos.h"

static void fill_ids(size_t start, size_t end, vm_t *vm, size_t id)
{
    for (size_t i = start; i < end; i++) {
        vm->ram[i % MEM_SIZE].id = id;
    }
}

static int loop_around(vm_t *vm, int i, size_t start_pos,
    uint8_t temp_ram[MEM_SIZE])
{
    size_t overflow = (start_pos + vm->champions[i].prog_size) - MEM_SIZE;
    size_t first_chunk_size = vm->champions[i].prog_size - overflow;

    if (fread(&temp_ram[start_pos], first_chunk_size,
        1, vm->champions[i].file) != 1)
        return FAILURE;
    if (overflow > 0) {
        if (fread(&temp_ram[0], overflow, 1, vm->champions[i].file) != 1)
            return FAILURE;
    }
    fill_ids(start_pos, start_pos + vm->champions[i].prog_size,
        vm, vm->champions[i].index);
    return SUCCESS;
}

static int copy_ram(uint8_t temp_ram[MEM_SIZE], vm_t *vm)
{
    for (size_t i = 0; i < MEM_SIZE; i++) {
        vm->ram[i].cell = temp_ram[i];
    }
    return SUCCESS;
}

static int set_ram(vm_t *vm, int i, size_t div, uint8_t temp_ram[MEM_SIZE])
{
    size_t start_pos = 0;
    size_t end_pos = 0;

    if (!vm || !vm->champions[i].file)
        return FAILURE;
    start_pos = (!vm->champions[i].pc) ? (i * div) : vm->champions[i].pc;
    end_pos = start_pos + vm->champions[i].prog_size;
    if (end_pos > MEM_SIZE)
        return loop_around(vm, i, start_pos, temp_ram);
    if (fread(&temp_ram[start_pos], vm->champions[i].prog_size,
        1, vm->champions[i].file) != 1)
        return FAILURE;
    vm->champions[i].pc = start_pos;
    vm->champions[i].address = start_pos;
    fill_ids(start_pos, end_pos,
        vm, vm->champions[i].index);
    return SUCCESS;
}

static int load_ram(vm_t *vm, size_t div)
{
    uint8_t temp_ram[MEM_SIZE] = {0};

    for (size_t i = 0; i < vm->champions_number; i++) {
        fseek(vm->champions[i].file, HEADER_LENGTH, SEEK_SET);
        if (set_ram(vm, i, div, temp_ram) == FAILURE)
            return FAILURE;
    }
    copy_ram(temp_ram, vm);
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
    vm->flags.a_flag = 0;
    return SUCCESS;
}
