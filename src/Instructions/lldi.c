/*
** EPITECH PROJECT, 2025
** lldi.c
** File description:
** lldi.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include <unistd.h>

/*
    similar to ldi without the % IDX_MOD. This operation modifies the carry
*/
static int get_s(vm_t *vm, champion_t *champ, type_t types[3])
{
    uint32_t bytes_taken = 0;
    uint32_t start = (champ->pc + types[0].value) % MEM_SIZE;

    for (size_t i = start; i < IND_SIZE; i++)
        bytes_taken += vm->ram[i].cell;
    return bytes_taken + types[1].value;
}

uint32_t instruction_lldi(vm_t *vm, champion_t *champ)
{
    type_t types[3] = {0};
    uint32_t s_value = 0;
    uint32_t saved_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    if (get_coding_bytes(types, vm, champ) == FAILURE) {
        champ->pc = saved_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    if (types[2].type != T_REG)
        return write(2, "Invalid ldi input.\n", 19), CYCLES_ERROR;
    s_value = get_s(vm, champ, types);
    for (size_t i = (champ->pc + s_value) % MEM_SIZE; i < REG_SIZE; i++)
        champ->reg[types[2].value] += vm->ram[i].cell;
    champ->carry = (champ->reg[types[1].value] == 0) ? 1 : 0;
    return LLDI_CYCLE;
}
