/*
** EPITECH PROJECT, 2025
** corewar.c
** File description:
** corewar.c
*/

#include "corewar.h"
#include <stdlib.h>
#include "macros.h"
#include "asm_struct.h"
#include "protos.h"
#include "instructions.h"
#include "op.h"

static void init_vm(vm_t *vm)
{
    vm->cycle = 0;
    vm->cycle_to_die = CYCLE_TO_DIE;
    vm->champions = NULL;
    vm->flags.a_flag = 0;
    vm->flags.dump_flag = 0;
    vm->flags.n_flag = 0;
    my_memset(vm->ram, 0, 0, MEM_SIZE);
    vm->champions_number = 0;
}

static int free_vm(int result, vm_t vm)
{
    if (!vm.champions)
        return result;
    for (size_t i = 0; i < (vm.champions_number - 1); i++) {
        if (vm.champions[i].children) {
            delete_parent(&vm.champions[i]);
            continue;
        }
        if (vm.champions[i].name)
            free(vm.champions[i].name);
        if (vm.champions[i].comment)
            free(vm.champions[i].comment);
        if (vm.champions[i].file)
            fclose(vm.champions[i].file);
    }
    free(vm.champions);
    return result;
}

int corewar(const int argc, const char *argv[])
{
    vm_t vm = {0};

    init_vm(&vm);
    if (flag_parsing(argc, argv, &vm) == ERROR)
        return free_vm(ERROR, vm);
    if (fill_ram(&vm) == FAILURE)
        return free_vm(ERROR, vm);
    for (size_t i = 0; i < MEM_SIZE; i++) {
        if (i % 100 == 0)
            printf("\n");
        printf("%02x ", vm.ram[i].cell);
    }
    printf("\n%d", instructions(&vm));
    return free_vm(SUCCESS, vm);
}
