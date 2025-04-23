/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** get_comment.c
*/

#include "protos.h"
#include "my.h"

char *get_comment(FILE *file)
{
    char comment[COMMENT_LENGTH + 1] = {0};

    if (!file)
        return NULL;
    if (fseek(file, PROG_NAME_LENGTH + 12, SEEK_SET) != 0)
        return NULL;
    if (fread(comment, 1, COMMENT_LENGTH, file) != COMMENT_LENGTH)
        return NULL;
    comment[COMMENT_LENGTH] = '\0';
    return my_strdup(comment);
}
