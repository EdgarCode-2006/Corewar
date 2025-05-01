/*
** EPITECH PROJECT, 2025
** ld.c
** File description:
** ld.c
*/

#include "asm_struct.h"
#include "instructions.h"
#include "macros.h"

/*
 * ld [DIR|IND], REG
 * - Loads value from memory into register
 * - First param: Direct value or indirect (address)
 * - Second param: Must be a register
 * - Modifies carry flag (1 if loaded value == 0)
*/

static int process_ld(type_t params[], champion_t *champ,
    uint32_t original_pc, vm_t *vm)
{
    uint32_t value = 0;
    uint32_t address = 0;

    if (params[0].type == T_DIR) {
        value = params[0].value;
    } else if (params[0].type == T_IND) {
        address = (original_pc + (params[0].value % IDX_MOD)) % MEM_SIZE;
        value = vm->ram[address].cell;
    } else {
        return CYCLES_ERROR;
    }
    champ->reg[params[1].value - 1] = value;
    champ->carry = (value == 0) ? 1 : 0;
    return LD_CYCLE;
}

uint32_t instruction_ld(vm_t *vm, champion_t *champ)
{
    type_t params[3] = {0};
    uint32_t original_pc = 0;

    if (!vm || !champ)
        return CYCLES_ERROR;
    original_pc = champ->pc;
    if (get_coding_bytes(params, vm, champ) == FAILURE) {
        champ->pc = original_pc + 1 % MEM_SIZE;
        return CYCLES_ERROR;
    }
    if (params[1].type != T_REG || params[1].value == 0 ||
        params[1].value >= REG_SIZE) {
        return CYCLES_ERROR;
    }
    return process_ld(params, champ, original_pc, vm);
}
