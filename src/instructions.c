/*
** EPITECH PROJECT, 2025
** instructions.c
** File description:
** instructions.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "protos.h"
#include "op.h"
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "my.h"
#include "instructions.h"

static const instruction_func_t instruction_table[INSTRUCTIONS_NUMBER + 1] = {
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
    uint8_t opcode = (vm->ram[champ->pc].cell);

    if (opcode < 1 || opcode > REG_NUMBER) {
        champ->pc = (champ->pc + 1) % MEM_SIZE;
        return;
    }
    champ->wait_cycles = instruction_table[opcode](vm, champ);
    return;
}

static void kill_champ(vm_t *vm, champion_t *champ)
{
    if (!vm || !champ)
        return;
    if ((vm->cycle - champ->last_live) >= vm->cycle_to_die)
        champ->alive = false;
}

static void loop(vm_t *vm, champion_t *champ)
{
    uint8_t op = 0;
    champion_t *child = NULL;

    if (!champ || !vm || champ->alive == false)
        return;
    kill_champ(vm, champ);
    if (champ->wait_cycles > 0)
        champ->wait_cycles--;
    if (champ->wait_cycles <= 0)
        opcodes(vm, champ);
    if (champ->children) {
        for (child = champ->children; child; child = child->next)
            loop(vm, child);
    }
}

static void print_dump(ram_t dump_ram[])
{
    for (size_t i = 0; i < MEM_SIZE; i++) {
        if ((i % 50) == 0)
            write(1, "\n", 1);
        my_put_nbr(dump_ram[i].cell, STDOUT_FILENO);
        write(1, " ", 1);
    }
    write(1, "\n", 1);
}

static void copy_ram(ram_t src[], ram_t dest[])
{
    for (size_t i = 0; i < MEM_SIZE; i++) {
        src[i].id = dest[i].id;
        src[i].cell = dest[i].cell;
    }
}

static size_t count_champs(vm_t *vm)
{
    size_t count = 0;

    for (size_t i = 0; i < vm->champions_number; i++) {
        if (vm->champions[i].alive == true)
            count += 1;
    }
    return count;
}

static void print_winner(vm_t *vm)
{
    for (size_t i = 0; i < vm->champions_number; i++) {
        if (vm->champions[i].alive == true) {
            my_putstr(vm->champions[i].name);
            write(1, ": is the winner.\n", 17);
            return;
        }
    }
    write(1, "Tie\n", 4);
}

int instructions(vm_t *vm)
{
    ram_t dump_ram[MEM_SIZE] = {0};

    while (vm->cycle_to_die > 0 && count_champs(vm) > 1) {
        for (size_t i = 0; i < vm->champions_number; i++)
            loop(vm, &vm->champions[i]);
        vm->cycle++;
        if (vm->live_nbr >= NBR_LIVE)
            vm->cycle_to_die -= CYCLE_DELTA;
        if (vm->cycle == (size_t)vm->flags.dump_flag)
            copy_ram(dump_ram, vm->ram);
    }
    if (vm->flags.dump_flag != -1)
        print_dump(dump_ram);
    print_winner(vm);
    return SUCCESS;
}
