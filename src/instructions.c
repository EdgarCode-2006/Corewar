/*
** EPITECH PROJECT, 2025
** instructions.c
** File description:
** instructions.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "op.h"
#include <stddef.h>
#include <unistd.h>
#include <stdint.h>
#include "my.h"
#include "instructions.h"

static const instruction_func_t instruction_table[INSTRUCTIONS_NUMBER] = {
    0x0000000000,
    instruction_live,
    instruction_ld,
    instruction_st,
    instruction_add,
    instruction_sub,
    instruction_and,
    instruction_or,
    instruction_xor,
    instruction_zjmp,
    instruction_ldi,
    instruction_sti,
    instruction_fork,
    instruction_lld,
    instruction_lldi,
    instruction_lfork,
    instruction_aff
};

static void opcodes(vm_t *vm, champion_t *champ)
{
    uint8_t opcode = vm->ram[champ->pc].cell;

    if (opcode < 1 || opcode > REG_NUMBER) {
        return;
    }
    champ->wait_cycles = instruction_table[opcode](vm, champ);
}

static int loop(vm_t *vm, champion_t *champ)
{
    uint8_t op = 0;
    int result = SUCCESS;

    if (champ->wait_cycles > 0) {
        champ->wait_cycles--;
        if (champ->wait_cycles == 0) {
            printf("%s %u\n", champ->name, vm->ram[champ->pc].cell);
            opcodes(vm, champ);
        }
    } else {
        op = vm->ram[champ->pc].cell;
        champ->wait_cycles = op == 0 || op > REG_NUMBER ? 0 :
            op_tab[op].nbr_cycles - 1;
    }
    if (result == FAILURE)
        return FAILURE;
    return SUCCESS;
}

static void print_dump(ram_t dump_ram[])
{
    for (size_t i = 0; i < MEM_SIZE; i++) {
        if ((i % 32) == 0)
            write(1, "\n", 1);
        my_put_nbr(dump_ram[i].cell, STDOUT_FILENO);
        write(1, " ", 1);
    }
    write(1, "\n", 1);
}

static void copy_ram(ram_t src[], ram_t dest[])
{
    for (int i = 0; i < MEM_SIZE; i++) {
        src[i].id = dest[i].id;
        src[i].cell = dest[i].cell;
    }
}

int instructions(vm_t *vm)
{
    int result = SUCCESS;
    ram_t dump_ram[MEM_SIZE] = {0};

    while (vm->cycle_to_die > 0 && vm->champions_number > 0) {
        for (size_t i = 0; i < vm->champions_number && result == SUCCESS; i++)
            result = loop(vm, &vm->champions[i]);
        if (result == FAILURE)
            return FAILURE;
        vm->cycle++;
        if (vm->cycle == vm->cycle_to_die) {
            vm->cycle = 0;
            vm->cycle_to_die -= CYCLE_DELTA;
        }
        if (vm->cycle == vm->flags.dump_flag)
            copy_ram(vm->ram, dump_ram);
    }
    if (vm->flags.dump_flag != 0)
        print_dump(dump_ram);
    return SUCCESS;
}
