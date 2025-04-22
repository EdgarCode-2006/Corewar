/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** swap32.c
*/

#include <stdint.h>

uint32_t swap_uint32(uint32_t val)
{
    return ((val >> 24) & 0x000000FF) | 
        ((val >> 8)  & 0x0000FF00) |
        ((val << 8)  & 0x00FF0000) |
        ((val << 24) & 0xFF000000);
}

