/*
** EPITECH PROJECT, 2025
** get_coding_bytes.c
** File description:
** get_coding_bytes.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "op.h"
#include <stddef.h>
#include <stdint.h>
#include "instructions.h"

uint32_t get_value(vm_t *vm, champion_t *champ, uint8_t size)
{
    uint32_t value = 0;

    if (!vm || !champ)
        return 0;
    printf("GET_VALUE: pc = %u, ram = %02x\n", champ->pc, vm->ram[champ->pc].cell);
    for (uint8_t i = 0; i < size; i++) {
        champ->pc += 1 % MEM_SIZE;
        printf("VALUE = %u\n", vm->ram[champ->pc].cell);
        value += vm->ram[champ->pc].cell;
    }
    printf("GET_VALUE_END: pc = %u, ram = %02x, VALUE = %d\n", champ->pc, vm->ram[champ->pc].cell, value);
    return value;
}

void get_coding_bytes(type_t *types, vm_t *vm, champion_t *champ)
{
    uint8_t type = 0;
    uint8_t coding_bytes = 0;
    size_t address = 0;
    uint8_t instruction = vm->ram[champ->pc].cell;
    printf(" START CODING BYTE PC = %u instruction %s\n", champ->pc, op_tab[instruction - 1].mnemonique);
    if (!types || !vm || !champ)
        return;
    champ->pc += 1 % MEM_SIZE;
    coding_bytes = vm->ram[champ->pc].cell;
    for (size_t i = 0; i < 3; i++) {
        address = champ->pc + 2 + i % MEM_SIZE;
        type = (coding_bytes >> (6 - 2 * i) & 0x03);
        types[i] = (type_t){FAILURE, FAILURE, FAILURE};
        if (type == 1)
            types[i] = (type_t){get_value(vm, champ, 1), T_REG, 1};
        if (type == 3)
            types[i] = (type_t){get_value(vm, champ, IND_SIZE), T_IND, IND_SIZE};
        if (type == 2)
            types[i] = (type_t){get_value(vm, champ, op_tab[instruction - 1].dir_size), T_DIR, op_tab[instruction - 1].dir_size};
        printf("TYPE = %u VALUE = %u\n", type, types[i].value);
    }
    champ->pc = champ->pc + 1 % MEM_SIZE;
    printf("CODING BYTE PC = %u\n", champ->pc);
}
