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

    get_coding_bytes(type, vm, champ);
    champ->reg[type[2].value] = champ->reg[type[0].value] &
        champ->reg[type[1].value];
    champ->carry = (champ->reg[type[1].value] == 0) ? 1 : 0;
    champ->pc = (champ->pc + 1 + type[0].size + type[1].size + type[2].size)
    % MEM_SIZE;
    return AND_CYCLE;
}
