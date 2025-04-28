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
    #define LIVE_CYCLE 10
    #define LD_CYCLE 5
    #define ST_CYCLE 5
    #define SUB_CYCLE 10
    #define ADD_CYCLE 10
    #define AND_CYCLE 6
    #define OR_CYCLE 6
    #define XOR_CYCLE 6
    #define ZJUMP_CYCLE 20
    #define LDI_CYCLE 25
    #define STI_CYCLE 25
    #define FORK_CYCLE 800
    #define LLD_CYCLE 10
    #define LLDI_CYCLE 50
    #define LFORK_CYCLE 1000
    #define AFF_CYCLE 2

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
uint32_t get_value(vm_t *vm, champion_t *champ, uint8_t size);
int instructions(vm_t *vm);
void write_to_ram(vm_t *vm, uint32_t value, uint32_t addr, uint8_t size);
int32_t get_param_value(champion_t *champ, type_t param);

#endif /* !INSTRUCTIONS_H_ */
