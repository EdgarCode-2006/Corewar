/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** display.c
*/

#include <ncurses.h>
#include "corewar.h"
#include "asm_struct.h"
#include "macros.h"
#include <string.h>
#include <unistd.h>

#define COLOR_PAIR_P1 1
#define COLOR_PAIR_P2 2
#define COLOR_PAIR_P3 3
#define COLOR_PAIR_P4 4
#define COLOR_PAIR_DEFAULT 5

void init_ncurses(void)
{
    initscr();
    start_color();
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100);
    
    init_pair(COLOR_PAIR_P1, COLOR_GREEN, COLOR_BLACK);
    init_pair(COLOR_PAIR_P2, COLOR_BLUE, COLOR_BLACK);
    init_pair(COLOR_PAIR_P3, COLOR_RED, COLOR_BLACK);
    init_pair(COLOR_PAIR_P4, COLOR_YELLOW, COLOR_BLACK);
    init_pair(COLOR_PAIR_DEFAULT, COLOR_WHITE, COLOR_BLACK);
}

static void print_top_bar(vm_t *vm)
{
    int max_x = 0;
    int max_y = 0;
    char *instruction = "skipping...";

    getmaxyx(stdscr, max_y, max_x);
    erase();
    mvprintw(0, 0, "CoreWar VM - Cycle: %d | Live Count: %d | CYCLE TO DIE: %d", 
             vm->cycle, vm->live_nbr, vm->cycle_to_die);
    for (size_t i = 0; i < vm->champions_number; i++) {
        attron(COLOR_PAIR((vm->champions[i].index % 4) + 1));
        if (vm->ram[(vm->champions[i].address + vm->champions[i].pc) % MEM_SIZE].cell - 1 < 0x10 &&
            vm->ram[(vm->champions[i].address + vm->champions[i].pc) % MEM_SIZE].cell - 1 > 0x0)
            instruction = op_tab[vm->ram[(vm->champions[i].address + vm->champions[i].pc) % MEM_SIZE].cell - 1].mnemonique;
        mvprintw(1 + i, 0, "Player %zu: %s - %s | Last live: %d | instruction: %s", 
                vm->champions[i].index, 
                vm->champions[i].name,
                vm->champions[i].alive ? "ALIVE" : "DEAD",
                vm->champions[i].last_live,
                instruction);
        attroff(COLOR_PAIR((vm->champions[i].index % 4) + 1));
    }
}

static bool check_in_champ(size_t i, champion_t champ)
{
    if ((champ.address + champ.pc) % MEM_SIZE == i) {
        return true;
    }
    return false;
}

static bool is_pc(vm_t *vm, size_t i, size_t id)
{
    if (!vm || !vm->champions)
        return false;
    for (size_t j = 0; j < vm->champions_number; j++) {
        if (vm->champions[j].index == id && check_in_champ(i, vm->champions[j])) {
            return true;
        }
        for (champion_t *child = vm->champions[j].children; child; child = child->next) {
            if (child->index == id && check_in_champ(i, *child)) {
                return true;
            }
        }
    }
    return false;
}
static void process_display(vm_t *vm, int x, int y, bool is_on_pc,
    int pair, size_t i)
{
    if (is_on_pc)
        attron(COLOR_PAIR_DEFAULT | A_BOLD | A_REVERSE);
    else
        attron(COLOR_PAIR(pair));
    mvprintw(y, x, "%02x", vm->ram[i].cell);
    if (is_on_pc)
        attroff(COLOR_PAIR_DEFAULT | A_BOLD | A_REVERSE);
    else
        attroff(COLOR_PAIR(pair));
}

static void display_loop(vm_t *vm, size_t i, size_t bytes_per_line)
{
    int x = 0;
    int y = 0;
    int pair = 0;
    bool is_on_pc = false;

    y = 4 + vm->champions_number + (i / bytes_per_line);
    x = (i % bytes_per_line) * 3;
    pair = COLOR_PAIR_DEFAULT;
    is_on_pc = is_pc(vm, i, vm->ram[i].id);
    if (vm->ram[i].id > 0) {
        pair = (vm->ram[i].id % 4) + 1;
    }
    process_display(vm, x, y, is_on_pc, pair, i);
}

void print_ram_state(vm_t *vm)
{
    int max_y = 0; 
    int max_x = 0;
    int bytes_per_line = 0;
    size_t bytes_to_display = 0;
    int available_lines = 0;

    if (!vm)
        return;
    getmaxyx(stdscr, max_y, max_x);
    erase();
    print_top_bar(vm);
    bytes_per_line = (max_x - 2) / 3;
    if (bytes_per_line < 1)
        bytes_per_line = 1;
    available_lines = max_y - (4 + vm->champions_number);
    if (available_lines < 1)
        available_lines = 1;
    bytes_to_display = bytes_per_line * available_lines;
    if (bytes_to_display > MEM_SIZE)
        bytes_to_display = MEM_SIZE;
    for (size_t i = 0; i < bytes_to_display; i++)
        display_loop(vm, i, bytes_per_line);
    refresh();
}
