/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** count_champs.c
*/

#include "asm_struct.h"

size_t count_champs(vm_t *vm)
{
    size_t count = 0;

    for (size_t i = 0; i < vm->champions_number; i++) {
        if (vm->champions[i].alive == true)
            count += 1;
    }
    return count;
}
