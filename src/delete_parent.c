/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** delete_parent.c
*/

#include "asm_struct.h"
#include "protos.h"
#include <stdlib.h>

void delete_parent(champion_t *parent)
{
    champion_t *child = NULL;
    champion_t *next_child = NULL;

    if (!parent)
        return;
    child = parent->children;
    while (child) {
        next_child = child->next;
        delete_parent(child);
        free(child);
        child = next_child;
    }
    free(parent->name);
    free(parent->comment);
    parent->children = NULL;
}
