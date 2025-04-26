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
    type_t type[3] = {0};

    get_coding_bytes(type, vm, champ);
    if (champ->carry == 1)
        champ->pc = (champ->pc + type[0].value) % IDX_MOD;
    return ZJUMP_CYCLE;
}
