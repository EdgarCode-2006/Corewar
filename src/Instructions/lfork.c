/*
** EPITECH PROJECT, 2025
** lfork.c
** File description:
** lfork.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include "protos.h"

/*
    similar to fork without the % IDX_MOD.
*/
uint32_t instruction_lfork(vm_t *vm, champion_t *champ)
{
    size_t new_pc = 0;
    size_t value = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    value = vm->ram[champ->pc].cell + vm->ram[(champ->pc + 1) % MEM_SIZE].cell;
    new_pc = (champ->pc + value) % MEM_SIZE;
    add_child(champ, vm, new_pc);
    champ->pc += 1 + DIR_SIZE;
    return LFORK_CYCLE;
}
