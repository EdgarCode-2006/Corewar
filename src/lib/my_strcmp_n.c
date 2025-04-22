/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** my_strdup_n.c
*/

int my_strcmp_n(char const *s1, char const *s2, char n)
{
    int i = 0;

    if (!s1)
        return -1;
    if (!s2)
        return 1;
    while (s1[i] || s2[i]) {
        if (s1[i] == n || s2[i] == n)
            break;
        if (s1[i] > s2[i])
            return 1;
        if (s1[i] < s2[i])
            return -1;
        i++;
    }
    return 0;
}
