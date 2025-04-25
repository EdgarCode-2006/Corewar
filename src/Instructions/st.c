/*
** EPITECH PROJECT, 2025
** st.c
** File description:
** st.c
*/

#include "asm_struct.h"
#include "macros.h"

/*
    PC + 34 % IDX_MOD into r3.
    0x03 (st) takes 2 parameters. It stores the first parameter’s value
    (which is a register) into the second (whether a register or a number).
    st r4, 34 stores the content of r4 at the address PC + 34 % IDX_MOD.
    st r3, r8 copies the content of r3 into r8.
*/
uint32_t instruction_st(vm_t *vm, champion_t *champ)
{
    return SUCCESS;
}
