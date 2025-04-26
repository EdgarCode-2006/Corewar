/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** write_addr.c
*/

#include "corewar.h"
#include "protos.h"
#include <stdint.h>

void write_to_ram(vm_t *vm, uint32_t value, size_t addr, uint8_t size)
{
    uint8_t new = 0;

    printf("WRITE AT %lu, VALUE = %u\n", addr, value);
    if (!vm)
        return;
    for (uint32_t i = 0; i < size; i++) {
        new = (value >> (6 - 2 * i)) & 0x3;
        vm->ram[(addr + i) % MEM_SIZE].cell = new;
    }
    for (size_t i = 0; i < MEM_SIZE; i++) {
        if (i % 100 == 0)
            printf("\n");
        printf("%02x ", vm->ram[i].cell);
    }
}
