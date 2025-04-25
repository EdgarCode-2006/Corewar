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

uint32_t instr_live(vm_t *vm, champion_t *champ);
uint32_t instr_ld(vm_t *vm, champion_t *champ);
uint32_t instr_st(vm_t *vm, champion_t *champ);
uint32_t instr_add(vm_t *vm, champion_t *champ);
uint32_t instr_sub(vm_t *vm, champion_t *champ);
uint32_t instr_and(vm_t *vm, champion_t *champ);
uint32_t instr_or(vm_t *vm, champion_t *champ);
uint32_t instr_xor(vm_t *vm, champion_t *champ);
uint32_t instr_zjmp(vm_t *vm, champion_t *champ);
uint32_t instr_ldi(vm_t *vm, champion_t *champ);
uint32_t instr_sti(vm_t *vm, champion_t *champ);
uint32_t instr_fork(vm_t *vm, champion_t *champ);
uint32_t instr_lld(vm_t *vm, champion_t *champ);
uint32_t instr_lldi(vm_t *vm, champion_t *champ);
uint32_t instr_lfork(vm_t *vm, champion_t *champ);
uint32_t instr_aff(vm_t *vm, champion_t *champ);
uint32_t get_coding_bytes(type_t *types, uint8_t coding_bytes);

#endif /* !INSTRUCTIONS_H_ */
