/*
** EPITECH PROJECT, 2025
** st.c
** File description:
** st.c
*/

#include "../../include/asm_struct.h"
#include "../../include/macros.h"
#include "../../include/instructions.h"
#include <unistd.h>

uint32_t instruction_st(vm_t *vm, champion_t *champ)
{
    type_t byte[3] = {0};
    uint32_t addr = 0;
    uint32_t saved_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    if (get_coding_bytes(byte, vm, champ) == FAILURE) {
        champ->pc = saved_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    if (byte[1].type == T_REG) {
        champ->reg[byte[1].value] = champ->reg[byte[0].value];
    } else {
        addr = (saved_pc + byte[1].value) % IDX_MOD;
        write_to_ram(vm, champ->reg[byte[0].value],
            addr % MEM_SIZE, DIR_SIZE);
    }
    return ST_CYCLE;
}
