/*
** EPITECH PROJECT, 2025
** live.c
** File description:
** live.c
*/

#include "asm_struct.h"
#include "macros.h"
#include "instructions.h"
#include "my.h"

/*
    takes 1 parameter: 4 bytes that represent the player’s number.
    It indicates that the player is alive.
*/
static void signal_parent(vm_t *vm, char const *champ_name)
{
    for (size_t i = 0; i < vm->champions_number; i++) {
        if (vm->champions[i].name &&
            !my_strcmp(champ_name, vm->champions[i].name))
            vm->champions[i].last_live = vm->cycle;
    }
}

static void print_live(champion_t *champ)
{
    my_putstr("The player ");
    my_put_nbr(champ->index, STDOUT);
    my_putstr(" - (");
    my_putstr(champ->name);
    my_putstr(") is alive.\n");
}

uint32_t instruction_live(vm_t *vm, champion_t *champ)
{
    if (!champ || !vm)
        return CYCLES_ERROR;
    signal_parent(vm, champ->name);
    if (!vm->flags.display_flag)
        print_live(champ);
    champ->pc += 5;
    vm->live_nbr += 1;
    return LIVE_CYCLE;
}
