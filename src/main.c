/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** main.c
*/

#include "corewar.h"
#include "macros.h"
#include "my.h"

static int print_help(void)
{
    my_putstr("USAGE\n./corewar [-dump nbr_cycle] [-d anim_speed] ");
    my_putstr("[[-n prog_number]");
    my_putstr(" [-a load_address] prog_name] ...\nDESCRIPTION-dump");
    my_putstr(" nbr_cycle dumps the memory after the nbr_cycle execution");
    my_putstr(" (if the round isn't already over)\n with the following");
    my_putstr(" format: 32 bytes/line in hexadecimal (A0BCDEFE1DD3...)\n-n");
    my_putstr(" prog_number sets the next program's number. By default, the");
    my_putstr(" first free number in the parameter order\n-a load_address ");
    my_putstr("sets the next program's loading address. When no address is ");
    my_putstr("specified,\n optimize the addresses so that the processes are");
    my_putstr(" as far away from each other as possible. The addresses are");
    my_putstr(" MEM_SIZE modulo.\n-d [animation_speed]: dictates the speed");
    my_putstr(" of the corewar animation.\n");
    return SUCCESS;
}

int main(const int argc, const char *argv[])
{
    if (!argv[0] || !argv[1])
        return ERROR;
    if (my_strcmp("-h", argv[1]) == 0)
        return print_help();
    return corewar(argc, argv);
}
