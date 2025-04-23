/*
** EPITECH PROJECT, 2022
** edgar
** File description:
** protos.h
*/

#ifndef PROTOS_T
    #define PROTOS_T
    #include "asm_struct.h"
    #include "op.h"
    #include "macros.h"
int flag_parsing(int const argc, char const *argv[], vm_t *vm);
int add_champions(vm_t *vm, FILE *file);
uint32_t swap_uint32(uint32_t val);
size_t get_prog_size(FILE *file, char *name);
char *get_comment(FILE *file);
int fill_ram(vm_t *vm);
#endif
