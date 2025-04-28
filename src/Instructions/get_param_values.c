/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** get_param_values.c
*/

#include "corewar.h"
#include "op.h"
#include "asm_struct.h"

int32_t get_param_value(champion_t *champ, type_t param)
{
    if (param.type == T_REG) {
        return champ->reg[param.value];
    } else if (param.type == T_DIR || param.type == T_IND) {
        return param.value;
    }
    return 0;
}
