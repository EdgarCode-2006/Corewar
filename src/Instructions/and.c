/*
** EPITECH PROJECT, 2025
** and.c
** File description:
** and.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    takes 3 parameters. It performs a binary AND between the first two
    parameters and stores the result into the third one (which must be a
    register).
    This operation modifies the carry. and r2, %0, r3 puts r2 & 0 into r3.
*/
uint32_t instruction_and(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};
    uint32_t vals[2] = {0};
    uint32_t saved_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    if (get_coding_bytes(type, vm, champ) == FAILURE) {
        champ->pc = saved_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    vals[0] = get_param_value(champ, type[0]);
    vals[1] = get_param_value(champ, type[1]);
    if ((int)type[2].value == FAILURE || type[2].value >= REG_SIZE)
        return CYCLES_ERROR;
    champ->reg[type[2].value] = vals[0] & vals[1];
    champ->carry = (champ->reg[type[1].value] == 0) ? 1 : 0;
    return ADD_CYCLE;
}
