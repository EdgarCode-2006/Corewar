/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** get_prog_size.c
*/

#include "protos.h"
#include "my.h"

size_t get_prog_size(FILE *file)
{
    size_t size = 0;

    fseek(file, 132, SEEK_SET);
    if (fread(&size, 4, 1, file) != 1) {
        return ERROR;
    }
    size = swap_uint32(size);
    fseek(file, 4, SEEK_SET);
    printf("%ld\n", size);
    return size;
}
