/*
** EPITECH PROJECT, 2025
** zjmp.c
** File description:
** zjmp.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    takes 1 parameter, which must be an index. It jumps to this index if the
    carry is worth 1. Otherwise, it does nothing but consumes the same time.
    zjmp %23 puts, if carry equals 1, PC + 23 % IDX_MOD into the PC.
*/
uint32_t instruction_zjmp(vm_t *vm, champion_t *champ)
{
    int32_t offset = 0;

    offset = (vm->ram[champ->pc].cell << 8) |
        vm->ram[(champ->pc + 1) % MEM_SIZE].cell;
    if (champ->carry == 1) {
        offset %= IDX_MOD;
        champ->pc = (champ->pc + offset) % MEM_SIZE;
    } else {
        champ->pc = (champ->pc + 1 + 2) % MEM_SIZE;
    }
    return ZJUMP_CYCLE;
}
