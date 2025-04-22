/*
** EPITECH PROJECT, 2024
** Edgar Duquesne
** File description:
** shel_protos.h
*/

#ifndef LIB
    #define LIB
    #include <stdio.h>

int my_putstr(char const *str);
int my_strlen(char const *str);
char *my_strstr(char *str, char const *to_find);
int my_put_nbr(int num, int port);
char *my_strdup(char *str);
int my_strcmp_n(char const *s1, char const *s2, char n);
char **my_duptab(char **tab);
int my_getnbr(char const *str);
char **my_str_to_word_array_n(char const *str, char const *spec);
char *my_strcat(char *dest, char const *src);
void my_free_word_array(char **tab);
int my_strcmp(char const *str_1, char const *str_2);
char *add_str(char *input_2, char *input);
char *my_strncpy(char *dest, char const *src, int n);
int my_str_isnum(char const *str);
void *my_memset(void *ptr, int value, size_t count);
void *my_realloc(void *ptr, size_t new_size, size_t old_size);
#endif
