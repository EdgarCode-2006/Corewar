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
    if (!parent)
        return;
    if (parent->name)
        free(parent->name);
    if (parent->comment)
        free(parent->comment);
    if (parent->children) {
        for (champion_t *temp = parent->children; temp; temp = temp->next) {
            delete_parent(temp);
            if (temp)
                free(temp);
        }
    }
}
