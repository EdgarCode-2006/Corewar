/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** delete_child.c
*/

#include "asm_struct.h"
#include "protos.h"
#include <stdlib.h>

static void free_elements(champion_t *child)
{
    if (!child)
        return;
    if (child->name)
        free(child->name);
    if (child->comment)
        free(child->comment);
    if (child->children)
        delete_parent(child);
    free(child);
}

void delete_child(champion_t **children, champion_t *child_to_del)
{
    champion_t *current = NULL;
    champion_t *prev = NULL;

    if (!children || !child_to_del)
        return;
    if (*children == child_to_del) {
        *children = child_to_del->next;
        free_elements(child_to_del);
        free(child_to_del);
        return;
    }
    current = *children;
    while (current && current != child_to_del) {
        prev = current;
        current = current->next;
    }
    if (!current)
        return;
    prev->next = current->next;
    free_elements(child_to_del);
}
