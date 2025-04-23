/*
** EPITECH PROJECT, 2025
** live.c
** File description:
** live.c
*/

#include "asm_struct.h"

/*
    takes 1 parameter: 4 bytes that represent the player’s number.
    It indicates that the player is alive.
*/
void instr_live(vm_t *vm, champion_t *champ)
{
    champ->pc = (champ->pc + 1 + DIR_SIZE) % MEM_SIZE;
    return;
}
