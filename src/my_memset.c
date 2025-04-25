/*
** EPITECH PROJECT, 2025
** memset.c
** File description:
** memset.c
*/

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "asm_struct.h"

void *my_memset(ram_t *ram, int value, size_t id, size_t count)
{
    if (!ram)
        return NULL;
    while (count) {
        ram->cell = (uint8_t)value;
        ram->id = id;
        ram++;
        count--;
    }
    return ram;
}
