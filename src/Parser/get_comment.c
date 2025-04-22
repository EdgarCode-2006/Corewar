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

    if (fread(comment, 1, COMMENT_LENGTH, file) != COMMENT_LENGTH) {
        perror("Failed to read name");
        return NULL;
    }
    comment[COMMENT_LENGTH] = '\0';
    fseek(file, COMMENT_LENGTH, SEEK_SET);
    return my_strdup(comment);
}
