/*
** EPITECH PROJECT, 2025
** sub.c
** File description:
** sub.c
*/

#include "asm_struct.h"
#include "macros.h"

/*
    similar to add, but performing a subtraction.
*/
uint32_t instruction_sub(vm_t *vm, champion_t *champ)
{
    champ->reg[2] = champ->reg[0] - champ->reg[1];
    champ->pc += 5;
    return SUCCESS;
}
