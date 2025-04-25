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

/*
    PC + 34 % IDX_MOD into r3.
    0x03 (st) takes 2 parameters. It stores the first parameter’s value
    (which is a register) into the second (whether a register or a number).
    st r4, 34 stores the content of r4 at the address PC + 34 % IDX_MOD.
    st r3, r8 copies the content of r3 into r8.
*/
uint32_t instruction_st(vm_t *vm, champion_t *champ)
{
    type_t byte[3] = {0};

    get_coding_bytes(byte, vm->ram[champ->pc + 1].cell);
    if (byte[0].type != T_REG) {
        write(2, "Invalid expresion for st.\n", 26);
        return FAILURE;
    }
    if (byte[1].type == T_REG)
        champ->reg[byte[1].value] = champ->reg[byte[0].value];
    else
        vm->ram[byte[1].value].cell = (champ->reg[byte[0].value] % MEM_SIZE);
    champ->pc += 4;
    return ST_CYCLE;
}
