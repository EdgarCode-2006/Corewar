/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** fill_ram.c
*/

#include "protos.h"
#include "my.h"

static int load_ram(FILE *file, vm_t *vm)
{
    return SUCCESS;
}

int fill_ram(vm_t *vm)
{
    int div = 0;

    if (!vm)
        return ERROR;
    div = MEM_SIZE / vm->champions_number;

    return SUCCESS;
}
