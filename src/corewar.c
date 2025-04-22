/*
** EPITECH PROJECT, 2025
** corewar.c
** File description:
** corewar.c
*/

#include "corewar.h"
#include "macros.h"
#include "asm_struct.h"
#include "protos.h"
#include "my.h"
#include "op.h"

static void init_vm(vm_t *vm)
{
    vm->carry = false;
    vm->cycle = 0;
    vm->champions = NULL;
    vm->flags.a_flag = FAILURE;
    vm->flags.dump_flag = FAILURE;
    vm->flags.n_flag = FAILURE;
    my_memset(vm->ram, 0, MEM_SIZE);
    vm->champions_number = 0;
}

int corewar(const int argc, const char *argv[])
{
    vm_t vm = {0};

    init_vm(&vm);
    if (flag_parsing(argc, argv, &vm) == FAILURE)
        return FAILURE;
    return SUCCESS;
}
