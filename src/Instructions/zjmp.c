/*
** EPITECH PROJECT, 2025
** zjmp.c
** File description:
** zjmp.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include <stdint.h>

/*
    takes 1 parameter, which must be an index. It jumps to this index if the
    carry is worth 1. Otherwise, it does nothing but consumes the same time.
    zjmp %23 puts, if carry equals 1, PC + 23 % IDX_MOD into the PC.
*/
uint32_t instruction_zjmp(vm_t *vm, champion_t *champ)
{
    int offset = 0;

    if (!champ || !vm)
        return CYCLES_ERROR;
    offset = (int16_t)(vm->ram[(champ->pc + 1) % MEM_SIZE].cell << 8) |
        vm->ram[(champ->pc + 2) % MEM_SIZE].cell;
    if (champ->carry == true) {
        champ->pc = (champ->pc + (offset % IDX_MOD)) % MEM_SIZE;
        champ->carry = false;
    } else {
        champ->pc = (champ->pc + 3) % MEM_SIZE;
    }
    return ZJUMP_CYCLE;
}
