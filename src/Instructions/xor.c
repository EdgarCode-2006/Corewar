/*
** EPITECH PROJECT, 2025
** xor.c
** File description:
** xor.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    similar to and, but performing a binary XOR (exclusive OR).
*/
uint32_t instruction_xor(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};

    get_coding_bytes(type, vm, champ);
    champ->reg[type[2].value] = champ->reg[type[0].value] ^
        champ->reg[type[1].value];
    champ->carry = (champ->reg[type[1].value] == 0) ? 1 : 0;
    champ->pc = (champ->pc + 2 + type[0].size + type[1].size + type[2].size)
    % MEM_SIZE;
    return XOR_CYCLE;
}
