/*
** EPITECH PROJECT, 2022
** edgar
** File description:
** asm_struct.h
*/

#ifndef STRUCT
    #define STRUCT
    #include <stddef.h>
    #include <stdio.h>
    #include <stdint.h>
    #include <stdbool.h>
    #include "op.h"

typedef struct label_s {
    char *label;
    int index;
} label_t;

typedef struct parsing_s {
    char *name;
    char *comment;
    int line_count;
    int label_index;
    int labels_count;
    int call_index;
    int call_count;
    label_t **labels;
    label_t **label_calls;
    char *fname;
} parsing_t;

typedef struct bin_s {
    int byte_index;
    int ref_b_index;
    label_t **labels;
    int label_index;
    int labels_count;
    int byte_count;
    FILE *cor_file;
} bin_t;

typedef struct flag_s {
    size_t a_flag;
    size_t n_flag;
    int display_flag;
    int dump_flag;
} flag_t;

typedef struct type_s {
    uint32_t value;
    uint8_t type;
    uint8_t size;
} type_t;

typedef struct champion_s {
    char *name;
    FILE *file;
    char *comment;
    size_t prog_size;
    size_t index;
    uint32_t wait_cycles;
    uint32_t last_live;
    uint32_t pc;
    uint32_t address;
    uint32_t reg[REG_NUMBER];
    bool carry;
    bool alive;
    struct champion_s *children;
    struct champion_s *next;
} champion_t;

typedef struct ram_s {
    uint8_t cell;
    size_t id;
} ram_t;

typedef struct vm_s {
    uint32_t cycle;
    uint32_t cycle_to_die;
    uint32_t live_nbr;
    champion_t *champions;
    ram_t ram[MEM_SIZE];
    size_t champions_number;
    flag_t flags;
} vm_t;

typedef struct coding_ctx_s {
    vm_t *vm;
    champion_t *champ;
    int index;
    uint8_t instr;
    uint8_t saved_pc;
} coding_ctx_t;


typedef uint32_t (*instruction_func_t)(vm_t *, champion_t *);

#endif
