/*
** EPITECH PROJECT, 2025
** memset.c
** File description:
** memset.c
*/

#include <stdint.h>
#include <stdio.h>

void *my_memset(void *ptr, int value, size_t count)
{
    uint8_t *p = ptr;

    while (count) {
        *p = (uint8_t)value;
        p++;
        count--;
    }
    return ptr;
}
