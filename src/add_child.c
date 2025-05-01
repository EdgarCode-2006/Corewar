/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** add_child.c
*/

#include "corewar.h"
#include "asm_struct.h"
#include <stdlib.h>
#include "my.h"
#include "op.h"

static void init_new_child(champion_t *parent,
    champion_t *new_child, size_t child_pc)
{
    new_child->children = NULL;
    new_child->pc = child_pc;
    new_child->file = NULL;
    new_child->alive = true;
    new_child->carry = parent->carry;
    new_child->name = my_strdup(parent->name);
    new_child->comment = my_strdup(parent->comment);
    new_child->address = new_child->pc;
    new_child->index = parent->index;
    new_child->last_live = 0;
    new_child->prog_size = parent->prog_size;
    new_child->wait_cycles = 0;
    for (size_t i = 0; i < REG_NUMBER; i++)
        new_child->reg[i] = parent->reg[i];
}

static void fill_ids(vm_t *vm, size_t start, size_t end, size_t index)
{
    for (size_t i = start; i < end; i++) {
        vm->ram[i % MEM_SIZE].id = index;
    }
}

void add_child(champion_t *parent, vm_t *vm, size_t child_pc)
{
    champion_t *new_child = malloc(sizeof(champion_t));

    if (new_child == NULL)
        return;
    init_new_child(parent, new_child, child_pc);
    new_child->next = parent->children;
    (parent->children) = new_child;
    fill_ids(vm, child_pc, parent->prog_size + child_pc, parent->index);
}
