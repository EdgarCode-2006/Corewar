/*
** EPITECH PROJECT, 2025
** get_coding_bytes.c
** File description:
** get_coding_bytes.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "op.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "instructions.h"

uint32_t get_value(vm_t *vm, champion_t *champ, uint8_t size)
{
    uint32_t value = 0;

    if (!vm || !champ)
        return 0;
    for (uint8_t i = 0; i < size; i++) {
        champ->pc += 1 % MEM_SIZE;
        value += vm->ram[champ->pc].cell;
    }
    return value;
}

static int get_index_op(uint8_t instruction)
{
    for (size_t i = 0; i < REG_NUMBER; i++) {
        if (op_tab[i].code == instruction)
            return i;
    }
    return FAILURE;
}

static bool fill_types(type_t *types, uint8_t coding, coding_ctx_t *ctx)
{
    uint8_t type = 0;

    for (size_t i = 0; i < 3; i++) {
        type = (coding >> (6 - 2 * i)) & 0x03;
        if ((type & op_tab[ctx->index].type[i]) == 0)
            return FAILURE;
        if (type == 1)
            types[i] = (type_t){get_value(ctx->vm, ctx->champ, 1), T_REG, 1};
        if (type == 3)
            types[i] = (type_t){get_value(ctx->vm, ctx->champ, IND_SIZE),
            T_IND, IND_SIZE};
        if (type == 2)
            types[i] = (type_t){get_value(ctx->vm, ctx->champ,
            op_tab[ctx->instr - 1].dir_size),
            T_DIR, op_tab[ctx->instr - 1].dir_size};
        if ((i + 1) == (size_t)op_tab[ctx->index].nbr_args)
            return true;
    }
    return true;
}

int get_coding_bytes(type_t *types, vm_t *vm, champion_t *champ)
{
    coding_ctx_t ctx;
    uint8_t coding;

    ctx.vm = vm;
    ctx.champ = champ;
    ctx.instr = vm->ram[champ->pc].cell;
    ctx.index = get_index_op(ctx.instr);
    ctx.saved_pc = champ->pc;
    champ->pc = (champ->pc + 1) % MEM_SIZE;
    if (!types || !vm || !champ || ctx.index == FAILURE)
        return FAILURE;
    coding = vm->ram[champ->pc].cell;
    if (fill_types(types, coding, &ctx) == false)
        return FAILURE;
    champ->pc = (champ->pc + 1) % MEM_SIZE;
    return SUCCESS;
}
