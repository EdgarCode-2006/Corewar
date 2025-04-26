/*
** EPITECH PROJECT, 2025
** fork.c
** File description:
** fork.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "protos.h"
#include "macros.h"

/*
    takes 1 parameter, which must be an index. It creates a new program that
    inherits different states from the parent. This program is executed at the
    address PC + first parameter % IDX_MOD.
*/
uint32_t instruction_fork(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};
    size_t new_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    get_coding_bytes(type, vm, champ);
    new_pc = (champ->pc + type[0].value) % IDX_MOD;
    add_child(champ, vm, new_pc % MEM_SIZE);
    champ->pc += (1 + type[0].size) % MEM_SIZE;
    return FORK_CYCLE;
}
