/*
** EPITECH PROJECT, 2025
** lld.c
** File description:
** lld.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    similar to ld without the % IDX_MOD. This operation modifies the carry
*/
uint32_t instruction_lld(vm_t *vm, champion_t *champ)
{
    type_t types[3] = {0};
    uint32_t saved_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    if (get_coding_bytes(types, vm, champ) == FAILURE) {
        champ->pc = saved_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    champ->reg[types[1].value] = vm->ram[champ->pc +
        (types[0].value)].cell;
    champ->carry = (champ->reg[types[1].value] == 0) ? 1 : 0;
    return LD_CYCLE;
}
