/*
** EPITECH PROJECT, 2025
** ldi.c
** File description:
** ldi.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include <unistd.h>

/*
    takes 3 parameters. The first two must be indexes or registers, the third
    one must be a register. This operation modifies the carry. ldi 3, %4, r1
    reads IND_SIZE bytes from the address PC + 3 % IDX_MOD, adds 4 to this
    value. The sum is named S. REG_SIZE bytes are read from the address
    PC + S % IDX_MOD and copied into r1.
*/
static int get_s(vm_t *vm, type_t types[3], uint32_t saved_pc)
{
    uint32_t bytes_taken = 0;
    uint32_t start = (saved_pc + types[0].value) % IDX_MOD;

    for (size_t i = start; i < IND_SIZE; i++)
        bytes_taken += vm->ram[i].cell;
    return bytes_taken + types[1].value;
}

uint32_t instruction_ldi(vm_t *vm, champion_t *champ)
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
    s_value = get_s(vm, types, saved_pc);
    for (size_t i = (saved_pc + s_value) % IDX_MOD; i < REG_SIZE; i++)
        champ->reg[types[2].value] += vm->ram[i].cell;
    champ->carry = (champ->reg[types[1].value] == 0) ? 1 : 0;
    return LD_CYCLE;
}
