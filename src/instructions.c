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
#include <string.h>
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
static void opcodes(vm_t *vm, champion_t *champ)
{
    champ->pc = champ->pc > champ->address + champ->prog_size ? champ->address : champ->pc;
    uint8_t opcode = vm->ram[champ->pc].cell;

    printf("addr = %u prog_size = %lu, PC = %u\n", champ->address, champ->prog_size, champ->pc);
    if (opcode < 1 || opcode > REG_NUMBER) {
        champ->pc = champ->pc + 1 % MEM_SIZE;
        return;
    }
    champ->wait_cycles = instruction_table[opcode](vm, champ);
    return;
}

static void loop(vm_t *vm, champion_t *champ)
static void loop(vm_t *vm, champion_t *champ)
{
    uint8_t op = 0;
    
    if (champ->wait_cycles > 0) {
        champ->wait_cycles--;
    }
    if (champ->wait_cycles <= 0) {
        printf("%s %u\n", champ->name, vm->ram[champ->pc].cell);
        opcodes(vm, champ);
    }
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
    while (vm->cycle_to_die > 0 && vm->champions_number > 0) {
        for (size_t i = 0; i < vm->champions_number; i++) {
            if (strcmp(vm->champions[i].name, "Tyron") == 0)
                loop(vm, &vm->champions[i]);
        }
        vm->cycle++;
        if (vm->cycle == vm->cycle_to_die) {
            vm->cycle = 0;
            vm->cycle_to_die -= CYCLE_DELTA;
        }
        // print_dump(vm->cycle, vm);
    }
    return SUCCESS;
}
