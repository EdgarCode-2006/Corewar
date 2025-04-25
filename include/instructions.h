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

uint32_t instruction_live(vm_t *vm, champion_t *champ);
uint32_t instruction_ld(vm_t *vm, champion_t *champ);
uint32_t instruction_st(vm_t *vm, champion_t *champ);
uint32_t instruction_add(vm_t *vm, champion_t *champ);
uint32_t instruction_sub(vm_t *vm, champion_t *champ);
uint32_t instruction_and(vm_t *vm, champion_t *champ);
uint32_t instruction_or(vm_t *vm, champion_t *champ);
uint32_t instruction_xor(vm_t *vm, champion_t *champ);
uint32_t instruction_zjmp(vm_t *vm, champion_t *champ);
uint32_t instruction_ldi(vm_t *vm, champion_t *champ);
uint32_t instruction_sti(vm_t *vm, champion_t *champ);
uint32_t instruction_fork(vm_t *vm, champion_t *champ);
uint32_t instruction_lld(vm_t *vm, champion_t *champ);
uint32_t instruction_lldi(vm_t *vm, champion_t *champ);
uint32_t instruction_lfork(vm_t *vm, champion_t *champ);
uint32_t instruction_aff(vm_t *vm, champion_t *champ);
void get_coding_bytes(type_t *types, vm_t *vm, champion_t *champ);

#endif /* !INSTRUCTIONS_H_ */
