/*
** EPITECH PROJECT, 2025
** get_coding_bytes.c
** File description:
** get_coding_bytes.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "op.h"
#include <stdint.h>
#include <sys/types.h>

void get_coding_bytes(type_t *types, vm_t *vm, champion_t *champ)
{
    uint8_t type = 0;
    uint8_t coding_bytes = 0;
    size_t address = 0;

    if (!types || !vm || !champ)
        return;
    coding_bytes = vm->ram[champ->pc + 1].cell;
    for (size_t i = 0; i < 3; i++) {
        address = champ->pc + 2 + i % MEM_SIZE;
        type = (coding_bytes >> (6 - 2 * i) & 0x03);
        types[i] = (type_t){FAILURE, FAILURE, FAILURE};
        if (type == 1)
            types[i] = (type_t){vm->ram[address].cell, T_REG, 1};
        if (type == 2)
            types[i] = (type_t){vm->ram[address].cell + vm->ram[address + 1].cell, T_IND, IND_SIZE};
        if (type == 3)
            types[i] = (type_t){vm->ram[address].cell + vm->ram[address + 1].cell, T_DIR, DIR_SIZE};
    }
}
