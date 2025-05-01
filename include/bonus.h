/*
** EPITECH PROJECT, 2022
** edgar
** File description:
** protos.h
*/

#ifndef BONUS_T
    #define BONUS_T
    #include "asm_struct.h"
void print_ram_state(vm_t *vm);
void init_ncurses(void);
void conclusion(vm_t *vm);
char inner_display(vm_t *vm, double delay);
int free_vm(int result, vm_t vm);
char update_pause(void);
#endif
