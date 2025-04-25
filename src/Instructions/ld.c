/*
** EPITECH PROJECT, 2025
** ld.c
** File description:
** ld.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"


/*
    takes 2 parameters. It loads the value of the first parameter into the
    second parameter, which must be a register (not the PC). This operation
    modifies the carry. ld 34, r3 loads the REG_SIZE bytes starting at the
    address PC + 34 % IDX_MOD into r3.
*/
uint32_t instruction_ld(vm_t *vm, champion_t *champ)
{
    type_t types[3] = {0};

    get_coding_bytes(types, vm->ram[champ->pc + 1].cell);
    champ->reg[types[1].value] = vm->ram[champ->pc +
        (types[0].value % IDX_MOD)].cell;
    if (champ->reg[types[1].value] == 0)
        champ->carry = 1;
    else
        champ->carry = 0;
    champ->pc = (champ->pc + 1 + types[0].size + types[1].size) % MEM_SIZE;
    return LD_CYCLE;
}
