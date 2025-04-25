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

uint32_t get_coding_bytes(type_t *types, uint8_t coding_bytes)
{
    uint8_t type = 0;

    if (!types)
        return;
    for (size_t i = 0; i < 3; i++) {
        type = (coding_bytes >> (6 - 2 * i) & 0x03);
        switch (type) {
            case 1:
                types[i] = (type_t){type, T_REG, REG_SIZE};
                break;
            case 2:
                types[i] = (type_t){type, T_IND, IND_SIZE};
                break;
            case 3:
                types[i] = (type_t){type, T_DIR, DIR_SIZE};
                break;
            default:
                types[i] = (type_t){type, FAILURE, FAILURE};
                break;
        }
    }
}
