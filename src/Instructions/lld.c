/*
** EPITECH PROJECT, 2025
** lld.c
** File description:
** lld.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    similar to ld without the % IDX_MOD. This operation modifies the carry
*/
uint32_t instruction_lld(vm_t *vm, champion_t *champ)
{
    type_t types[3] = {0};

    get_coding_bytes(types, vm, champ);
    champ->reg[types[1].value] = vm->ram[champ->pc +
        (types[0].value)].cell;
    champ->carry = (champ->reg[types[1].value] == 0) ? 1 : 0;
    return LD_CYCLE;
}
