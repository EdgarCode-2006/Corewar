/*
** EPITECH PROJECT, 2025
** live.c
** File description:
** live.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"

/*
    takes 1 parameter: 4 bytes that represent the player’s number.
    It indicates that the player is alive.
*/
uint32_t instruction_live(vm_t *vm, champion_t *champ)
{
    champ->last_live = vm->cycle;
    printf("The player %lu(%s) is alive.\n", champ->index, champ->name);
    champ->pc = (champ->pc + 1 + DIR_SIZE) % MEM_SIZE;
    return LIVE_CYCLE;
}
