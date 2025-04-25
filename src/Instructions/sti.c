/*
** EPITECH PROJECT, 2025
** sti.c
** File description:
** sti.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    takes 3 parameters. The first one must be a register. The other two can be
    indexes or registers. sti r2, %4, %5 copies the content of r2 into the
    address PC + (4+5)% IDX_MOD
*/
uint32_t instruction_sti(vm_t *vm, champion_t *champ)
{
    return STI_CYCLE;
}
