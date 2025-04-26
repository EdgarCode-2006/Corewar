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

    get_coding_bytes(type, vm, champ);
    champ->reg[type[2].value] = champ->reg[type[0].value] -
        champ->reg[type[1].value];
    champ->carry = (champ->reg[type[1].value] == 0) ? 1 : 0;
    return SUB_CYCLE;
}
