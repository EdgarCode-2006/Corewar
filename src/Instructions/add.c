/*
** EPITECH PROJECT, 2025
** add.c
** File description:
** add.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    takes 3 registers as parameters. It adds the content of the first two and
    puts the sum into the third one (which must be a register). This operation
    modifies the carry. add r2, r3, r5 adds the content of r2 and r3 and puts
    the result into r5.
*/
uint32_t intstr_add(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};

    get_coding_bytes(type, vm->ram[champ->pc + 1].cell);
    champ->reg[type[2].value] = champ->reg[type[0].value] +
        champ->reg[type[1].value];
    if (champ->reg[type[2].value] == 0)
        champ->carry = 1;
    else
        champ->carry = 0;
    champ->pc = (champ->pc + 1 + type[0].size + type[1].size + type[2].size)
        % MEM_SIZE;
    return ADD_CYCLE;
}
