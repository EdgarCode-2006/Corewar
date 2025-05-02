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
#include "my.h"
#include <unistd.h>

static void init_vm(vm_t *vm)
{
    vm->cycle = 0;
    vm->cycle_to_die = CYCLE_TO_DIE;
    vm->champions = NULL;
    vm->live_nbr = 0;
    vm->flags.a_flag = 0;
    vm->flags.dump_flag = -1;
    vm->flags.display_flag = 0;
    vm->flags.n_flag = 0;
    my_memset(vm->ram, 0, 0, MEM_SIZE);
    vm->champions_number = 0;
}

static void print_winner(vm_t vm)
{
    for (size_t i = 0; i < vm.champions_number; i++) {
        if (vm.champions[i].alive == true) {
            my_putstr(vm.champions[i].name);
            write(1, ": is the winner.\n", 17);
            return;
        }
    }
    write(1, "Tie\n", 4);
}

int corewar(const int argc, const char *argv[])
{
    vm_t vm = {0};
    int result = 0;

    init_vm(&vm);
    if (flag_parsing(argc, argv, &vm) == ERROR)
        return free_vm(ERROR, vm);
    if (fill_ram(&vm) == FAILURE)
        return free_vm(ERROR, vm);
    result = instructions(&vm);
    print_winner(vm);
    return free_vm(result, vm);
}
