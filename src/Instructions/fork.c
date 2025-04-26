/*
** EPITECH PROJECT, 2025
** fork.c
** File description:
** fork.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "op.h"
#include "protos.h"
#include "macros.h"

/*
    takes 1 parameter, which must be an index. It creates a new program that
    inherits different states from the parent. This program is executed at the
    address PC + first parameter % IDX_MOD.
*/
uint32_t instruction_fork(vm_t *vm, champion_t *champ)
{
    size_t new_pc = 0;
    uint32_t value = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    value = vm->ram[champ->pc].cell + vm->ram[(champ->pc + 1) % MEM_SIZE].cell;
    new_pc = (champ->pc + value) % IDX_MOD;
    add_child(champ, vm, new_pc % MEM_SIZE);
    champ->pc += 1 + IND_SIZE;
    return FORK_CYCLE;
}
