/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** conclusion.c
*/

#include "curses.h"
#include "protos.h"
#include "asm_struct.h"
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

char get_sec_clock(int delay, vm_t vm)
{
    time_t refresh_time = time(NULL);
    time_t curr_time = time(NULL);

    while (1) {
        curr_time = time(NULL);
        if (getch() == 'q') {
            free_vm(SUCCESS, vm);
            endwin();
            exit(0);
        }
        if ((curr_time - refresh_time) >= delay) {
            break;
        }
    }
    return '\0';
}

char get_nano_clock(double delay, vm_t vm)
{
    struct timespec duration;
    int whole_part = (int)delay;
    char ch = '\0';

    duration.tv_sec = 0;
    duration.tv_nsec = 0;
    duration.tv_nsec = (delay - whole_part) * 100000000;
    while (1) {
        ch = get_sec_clock(whole_part, vm);
        if (ch == 'q')
            return 'q';
        nanosleep(&duration, NULL);
        break;
    }
    return '\0';
}

int inner_display(vm_t *vm, double delay)
{
    print_ram_state(vm);

    if (get_nano_clock(delay, *vm) == 'q')
        return 1;
    if (count_champs(vm) <= 1)
        return 1;
    return SUCCESS;
}

void conclusion(vm_t *vm)
{
    print_ram_state(vm);
    mvprintw(LINES/2, COLS/2 - 10, "BATTLE COMPLETE");
    refresh();
    endwin();
}
