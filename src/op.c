/*
** EPITECH PROJECT, 2022
** edgar
** File description:
** op.c
*/

#include "op.h"

const op_t op_tab[] = {
    {"live", 1, {T_DIR}, 0x01, 0, 4, 10, "alive"},
    {"ld", 2, {T_DIR | T_IND, T_REG}, 0x02, 1, 4, 5, "load"},
    {"st", 2, {T_REG, T_IND | T_REG}, 0x03, 1, 4, 5, "store"},
    {"add", 3, {T_REG, T_REG, T_REG}, 0x04, 1, 4, 10, "addition"},
    {"sub", 3, {T_REG, T_REG, T_REG}, 0x05, 1, 4, 10, "soustraction"},
    {"and", 3, {T_REG | T_DIR | T_IND, T_REG | T_IND | T_DIR, T_REG}, 0x06,
        1, 4, 6, "et (and  r1, r2, r3   r1&r2 -> r3"},
    {"or", 3, {T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG},
        0x07, 1, 4, 6, "ou  (or   r1, r2, r3   r1 | r2 -> r3"},
    {"xor", 3, {T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG},
        0x08, 1, 4, 6, "ou (xor  r1, r2, r3   r1^r2 -> r3"},
    {"zjmp", 1, {T_DIR}, 0x09, 0, 2, 20, "jump if zero"},
    {"ldi", 3, {T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG},
        0x0A, 1, 2, 25, "load index"},
    {"sti", 3, {T_REG, T_REG | T_DIR | T_IND, T_DIR | T_REG},
        0x0B, 1, 2, 25, "store index"},
    {"fork", 1, {T_DIR}, 0x0C, 0, 2, 800, "fork"},
    {"lld", 2, {T_DIR | T_IND, T_REG}, 0x0D, 1, 4, 10, "long load"},
    {"lldi", 3, {T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG}, 0x0E, 1, 2, 50,
        "long load index"},
    {"lfork", 1, {T_DIR}, 0x0F, 0, 2, 1000, "long fork"},
    {"aff", 1, {T_REG}, 0x10, 1, 4, 2, "aff"},
    {0, 0, {0}, 0, 0, 0, 0, 0}
};
