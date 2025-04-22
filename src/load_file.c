/*
** EPITECH PROJECT, 2025
** load_file.c
** File description:
** load_file.c
*/

#include "macros.h"
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include "my.h"

bool check_extension(const char *filename)
{
    int len = my_strlen(filename);
    int extension_len = my_strlen(COR_EXTENSION);
    FILE *file = fopen(filename, "rb");

    if (len == FAILURE || extension_len == FAILURE || !file)
        return false;
    fclose(file);
    if (my_strcmp(&filename[len - extension_len], COR_EXTENSION) == SUCCESS)
        return true;
    return false;
}

int load_file(const int argc, const char *argv[])
{
    if (!argv || argc < 2)
        return write(STDERR, "INIT: Too few warrior\n", 22), FAILURE;
    for (size_t i = 1; i < argc; i++)
        if (check_extension(argv[i]) == false) {
            write(STDERR, argv[i], my_strlen(argv[i]));
            write(STDERR, ": not a .cor file\n", 18);
        }
    return SUCCESS;
}
