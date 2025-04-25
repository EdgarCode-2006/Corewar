/*
** EPITECH PROJECT, 2025
** fork.c
** File description:
** fork.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    takes 1 parameter, which must be an index. It creates a new program that
    inherits different states from the parent. This program is executed at the
    address PC + first parameter % IDX_MOD.
*/
uint32_t instruction_fork(vm_t *vm, champion_t *champ)
{
    return FORK_CYCLE;
}
