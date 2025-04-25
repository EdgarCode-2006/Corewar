/*
** EPITECH PROJECT, 2025
** instructions.c
** File description:
** instructions.h
*/

#ifndef INSTRUCTIONS_H_
    #define INSTRUCTIONS_H_
    #define INSTRUCTIONS_NUMBER 17
    #include "asm_struct.h"

void instr_live(vm_t *vm, champion_t *champ);
void instr_ld(vm_t *vm, champion_t *champ);
void instr_st(vm_t *vm, champion_t *champ);
void instr_add(vm_t *vm, champion_t *champ);
void instr_sub(vm_t *vm, champion_t *champ);
void instr_and(vm_t *vm, champion_t *champ);
void instr_or(vm_t *vm, champion_t *champ);
void instr_xor(vm_t *vm, champion_t *champ);
void instr_zjmp(vm_t *vm, champion_t *champ);
void instr_ldi(vm_t *vm, champion_t *champ);
void instr_sti(vm_t *vm, champion_t *champ);
void instr_fork(vm_t *vm, champion_t *champ);
void instr_lld(vm_t *vm, champion_t *champ);
void instr_lldi(vm_t *vm, champion_t *champ);
void instr_lfork(vm_t *vm, champion_t *champ);
void instr_aff(vm_t *vm, champion_t *champ);
void get_coding_bytes(type_t *types, uint8_t coding_bytes);

#endif /* !INSTRUCTIONS_H_ */
