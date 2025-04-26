/*
** EPITECH PROJECT, 2025
** lfork.c
** File description:
** lfork.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include "protos.h"

/*
    similar to fork without the % IDX_MOD.
*/
uint32_t instruction_lfork(vm_t *vm, champion_t *champ)
{
    type_t type[3] = {0};
    size_t new_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    get_coding_bytes(type, vm, champ);
    new_pc = (champ->pc + type[0].value) % MEM_SIZE;
    add_child(champ, vm, new_pc);
    champ->pc += (1 + type[0].size) % MEM_SIZE;
    return LFORK_CYCLE;
}
