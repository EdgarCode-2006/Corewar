/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** delete_parent.c
*/

#include "asm_struct.h"
#include "protos.h"
#include <stdlib.h>

static void unfill_ids(vm_t *vm, size_t start, size_t end, size_t index)
{
    for (size_t i = start; i < end; i++) {
        vm->ram[i % MEM_SIZE].id = index;
    }
}

void delete_parent(champion_t *parent, vm_t *vm)
{
    champion_t *child = NULL;
    champion_t *next_child = NULL;

    if (!parent)
        return;
    child = parent->children;
    while (child) {
        next_child = child->next;
        delete_parent(child, vm);
        free(child);
        child = next_child;
    }
    free(parent->name);
    free(parent->comment);
    unfill_ids(vm, parent->address, parent->address + parent->prog_size, 0);
    parent->children = NULL;
}
