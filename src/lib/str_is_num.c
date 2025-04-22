/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** str_is_num.c
*/

int my_str_isnum(char const *str)
{
    int i = 0;

    if (!str)
        return 0;
    while (str[i] != '\0') {
        if (str[i] >= '0' && str[i] <= '9') {
            i++;
            continue;
        }
        if (str[i] <= 32 || str[i] == '-' || str[i] == '.') {
            i++;
            continue;
        }
        return 0;
    }
    return 1;
}
