/*
** EPITECH PROJECT, 2025
** sub.c
** File description:
** sub.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    similar to add, but performing a subtraction.
*/
uint32_t instruction_sub(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};

    get_coding_bytes(type, vm->ram[champ->pc + 1].cell);
    champ->reg[type[2].value] = champ->reg[type[0].value] -
        champ->reg[type[1].value];
    if (champ->reg[type[2].value] == 0)
        champ->carry = 1;
    else
        champ->carry = 0;
    champ->pc = (champ->pc + 1 + type[0].size + type[1].size + type[2].size)
        % MEM_SIZE;
    return SUB_CYCLE;
}
