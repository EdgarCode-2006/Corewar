/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** get_prog_size.c
*/

#include "protos.h"
#include "my.h"
#include <unistd.h>

size_t get_prog_size(FILE *file, char *name)
{
    uint32_t size = 0;

    if (!file || !name)
        return FAILURE;
    if (fseek(file, PROG_NAME_LENGTH + 8, SEEK_SET) != 0)
        return FAILURE;
    if (fread(&size, 4, 1, file) != 1) {
        return FAILURE;
    }
    size = swap_uint32(size);
    if (size > MEM_SIZE) {
        write(STDERR, name, my_strlen(name));
        write(STDERR, ": Champion is too large.\n", 23);
        return FAILURE;
    }
    return size;
}
