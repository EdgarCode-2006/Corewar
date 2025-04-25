/*
** EPITECH PROJECT, 2025
** and.c
** File description:
** and.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
    takes 3 parameters. It performs a binary AND between the first two
    parameters and stores the result into the third one (which must be a
    register).
    This operation modifies the carry. and r2, %0, r3 puts r2 & 0 into r3.
*/
uint32_t instruction_and(vm_t *vm, champion_t *champ)
{
    return AND_CYCLE;
}
