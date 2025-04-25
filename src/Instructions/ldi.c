/*
** EPITECH PROJECT, 2025
** ldi.c
** File description:
** ldi.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    takes 3 parameters. The first two must be indexes or registers, the third
    one must be a register. This operation modifies the carry. ldi 3, %4, r1
    reads IND_SIZE bytes from the address PC + 3 % IDX_MOD, adds 4 to this
    value. The sum is named S. REG_SIZE bytes are read from the address
    PC + S % IDX_MOD and copied into r1.
*/
uint32_t instruction_ldi(vm_t *vm, champion_t *champ)
{
    return LDI_CYCLE;
}
