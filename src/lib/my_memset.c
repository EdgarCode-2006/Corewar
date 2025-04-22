/*
** EPITECH PROJECT, 2025
** memset.c
** File description:
** memset.c
*/

#include <stdio.h>

void *my_memset(void *ptr, int value, size_t count)
{
    unsigned char *p = ptr;

    while (count) {
        *p = (unsigned char)value;
        p++;
        count--;
    }
    return ptr;
}
