/*
** EPITECH PROJECT, 2025
** sti.c
** File description:
** sti.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include "op.h"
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
    uint32_t addr = 0;
    uint32_t saved_pc = 0;
    uint32_t vals[2] = {0};

    if (!champ || !vm)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    get_coding_bytes(byte, vm, champ);
    if (byte[0].type != T_REG)
        return write(2, "Invalid expression for sti.\n", 27), FAILURE;
    vals[0] = get_param_value(champ, byte[1]);
    vals[1] = get_param_value(champ, byte[2]);
    addr = (saved_pc + ((vals[0] +
        vals[1]) % IDX_MOD));
    write_to_ram(vm, champ->reg[byte[0].value], addr % MEM_SIZE, DIR_SIZE);
    return STI_CYCLE;
}
