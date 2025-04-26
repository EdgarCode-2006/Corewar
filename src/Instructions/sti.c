/*
** EPITECH PROJECT, 2025
** sti.c
** File description:
** sti.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include <stdio.h>
#include <unistd.h>

/*
    takes 3 parameters. The first one must be a register. The other two can be
    indexes or registers. sti r2, %4, %5 copies the content of r2 into the
    address PC + (4+5)% IDX_MOD
*/
uint32_t instruction_sti(vm_t *vm, champion_t *champ)
{
    type_t byte[3] = {0};
    size_t add = 0;

    get_coding_bytes(byte, vm, champ);
    if (byte[0].type != T_REG)
        return write(2, "Invalid expression for sti.\n", 27), FAILURE;
    add = champ->pc + champ->reg[byte[1].value] + champ->reg[byte[2].value];
    vm->ram[(add % MEM_SIZE)].cell = champ->reg[byte[0].value];
    champ->pc = (champ->pc + 2 + byte[0].size + byte[1].size + byte[2].size)
        % MEM_SIZE;
    printf("STI -> PC = %u, SIZE 1 = %u, SIZE 2 = %u, SIZE 3 = %u\n", champ->pc, byte[0].size, byte[1].size, byte[2].size);
    return STI_CYCLE;
}
