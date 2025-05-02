/*
** EPITECH PROJECT, 2025
** aff.c
** File description:
** aff.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>

uint32_t instruction_aff(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};
    char temp = '\0';
    uint32_t saved_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    saved_pc = champ->pc;
    if (get_coding_bytes(type, vm, champ) == FAILURE) {
        champ->pc = saved_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    if (type[0].type != T_REG)
        return write(2, "Invalid aff input.\n", 19), CYCLES_ERROR;
    temp = type[0].value % 256;
    if (write(1, &temp, 1) == -1)
        return CYCLES_ERROR;
    return AFF_CYCLE;
}
