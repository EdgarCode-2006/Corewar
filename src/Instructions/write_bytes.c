/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** write_addr.c
*/

#include "corewar.h"
#include "protos.h"
#include <stdint.h>

void write_to_ram(vm_t *vm, uint32_t value, uint32_t addr, uint8_t size)
{
    uint8_t byte = 0;

    if (!vm || size == 0 || size > 4)
        return;
    for (uint32_t i = 0; i < size; i++) {
        byte = (value >> (8 * (size - 1 - i))) & 0xFF;
        vm->ram[(addr + i) % MEM_SIZE].cell = byte;
    }
}
