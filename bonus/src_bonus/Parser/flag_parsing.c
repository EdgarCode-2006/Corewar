/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** flag_parsing.c
*/

#include "../include/protos.h"
#include "my.h"
#include <unistd.h>

static int is_num(char const *str)
{
    for (int i = 0; str[i]; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

static int check_dump(vm_t *vm, char const *argv[], int *i)
{
    if (!my_strcmp(argv[*i], "-dump")) {
        vm->flags.dump_flag = my_getnbr(argv[*i + 1]);
        if (!vm->flags.dump_flag) {
            write(STDERR, "Invalid dump value.\n", 20);
            return FAILURE;
        }
        *i += 1;
        return SUCCESS;
    }
    if (!my_strcmp(argv[*i], "-d")) {
        vm->flags.display_flag = my_getnbr(argv[*i + 1]);
        if (!vm->flags.dump_flag) {
            write(STDERR, "Invalid disp value.\n", 20);
            return FAILURE;
        }
        *i += 1;
        return SUCCESS;
    }
    return write(STDERR, "Unknown flag.\n", 14), FAILURE;
}

static int check_arg(char const *argv[], int *i, vm_t *vm)
{
    if (!argv || !i || !argv[*i] || !argv[*i + 1] ||
        !argv[*i][0])
        return FAILURE;
    if (!is_num(argv[*i + 1]))
        return write(STDERR, "Flag input must be a positive number.\n", 29),
            FAILURE;
    switch (argv[*i][1]) {
        case 'n':
            vm->flags.n_flag = my_getnbr(argv[*i + 1]);
            break;
        case 'a':
            vm->flags.a_flag = my_getnbr(argv[*i + 1]) % MEM_SIZE;
            break;
        case 'd':
            return check_dump(vm, argv, i);
        default:
            return write(STDERR, "Unknown flag.\n", 14), FAILURE;
    }
    *i += 1;
    return SUCCESS;
}

static bool check_extension(const char *filename, vm_t *vm)
{
    int len = my_strlen(filename);
    int extension_len = my_strlen(COR_EXTENSION);
    FILE *file = fopen(filename, "rb");

    if (len == FAILURE || extension_len == FAILURE || !file)
        return false;
    if (add_champions(vm, file) == FAILURE) {
        fclose(file);
        return false;
    }
    if (my_strcmp(&filename[len - extension_len], COR_EXTENSION) == SUCCESS)
        return true;
    write(STDERR, filename, my_strlen(filename));
    write(STDERR, ": not a .cor file\n", 18);
    return false;
}

static int load_file(char const *arg, vm_t *vm)
{
    if (!arg)
        return write(STDERR, "Missing champions.\n", 19), FAILURE;
    if (check_extension(arg, vm) == false)
        return FAILURE;
    return SUCCESS;
}

static int manage_args(char const *argv[], int *i, vm_t *vm)
{
    if (argv[*i][0] != '-') {
        if (load_file(argv[*i], vm) == FAILURE)
            return FAILURE;
        return SUCCESS;
    }
    if (check_arg(argv, i, vm) == FAILURE)
        return FAILURE;
    return SUCCESS;
}

int flag_parsing(int const argc, char const *argv[], vm_t *vm)
{
    if (!argv || argc < 2)
        return write(STDERR, "INIT: Too few warrior\n", 22), FAILURE;
    for (int i = 1; i < argc; i++) {
        if (manage_args(argv, &i, vm) == FAILURE)
            return ERROR;
    }
    if (vm->flags.a_flag || vm->flags.n_flag) {
        write(STDERR, "Missing .cor file after flag.\n", 30);
        return ERROR;
    }
    if (vm->champions_number < 2) {
        write(STDERR, "Not enough champions for CoreWar.\n", 34);
        return ERROR;
    }
    return SUCCESS;
}
