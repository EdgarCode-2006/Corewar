/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** free_vm.c
*/

#include "asm_struct.h"
#include "protos.h"
#include <stdlib.h>

int free_vm(int result, vm_t vm)
{
    if (!vm.champions)
        return result;
    for (size_t i = 0; i < vm.champions_number; i++) {
        if (vm.champions[i].file)
            fclose(vm.champions[i].file);
        delete_parent(&vm.champions[i], &vm);
    }
    free(vm.champions);
    return result;
}
