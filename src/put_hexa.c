/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** put_hexa.c
*/

#include <unistd.h>
#include <stdio.h>


static void display_value(int const num)
{
    char const ref[16] = {'0', '1', '2', '3', '4', '5', '6',
                        '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
    char disp_char = ref[num];

    write(1, &disp_char, 1);
}

static int power(int base, int exponent)
{
    int result = 1;

    for (int i = 0; i < exponent; i++)
        result *= base;
    return result;
}

void put_hexa(int num)
{
    int len = 0;
    int divisor = 0;
    int digit = 0;

    if (num == 0) {
        display_value(0);
        display_value(0);
        return;
    }
    while (power(16, len + 1) <= num)
        len++;
    if (len == 0)
        display_value(0);
    for (int i = len; i >= 0; i--) {
        divisor = power(16, i);
        digit = num / divisor;
        display_value(digit);
        num -= digit * divisor;
    }
}
