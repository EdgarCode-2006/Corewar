/*
** EPITECH PROJECT, 2024
** edgar
** File description:
** test_corewar.c
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "protos.h"
#include "corewar.h"
#include <stdio.h>

void redirect_stdout(void) {
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(functional_test, one_champion)
{
    const char *argv[] = {"./corewar", "tests/files/bill.cor", NULL};

    cr_assert(corewar(2, argv) == ERROR);
}

Test(functional_test, not_a_cor)
{
    const char *argv[] = {"./corewar", "tests/files/bill.coco", NULL};

    cr_assert(corewar(2, argv) == ERROR);
}

Test(functional_test, bad_flag_a)
{
    const char *argv[] = {"./corewar", "-a", NULL};

    cr_assert(corewar(2, argv) == ERROR);
}

Test(functional_test, bad_flag_n)
{
    const char *argv[] = {"./corewar", "-n", NULL};

    cr_assert(corewar(2, argv) == ERROR);
}

Test(functional_test, bad_dump)
{
    const char *argv[] = {"./corewar", "-dump", NULL};

    cr_assert(corewar(2, argv) == ERROR);
}

Test(functional_test, flag_a_notnum)
{
    const char *argv[] = {"./corewar", "-a", "toto", NULL};

    cr_assert(corewar(3, argv) == ERROR);
}

Test(functional_test, correct_files)
{
    const char *argv[] = {"./corewar", "tests/files/bill.cor", "tests/files/tyron.cor", NULL};

    cr_assert(corewar(3, argv) == SUCCESS);
}

Test(functional_test, same_a)
{
    const char *argv[] = {"./corewar", "-a", "56", "tests/files/bill.cor", "-a", "56", "tests/files/tyron.cor", NULL};

    cr_assert(corewar(7, argv) == ERROR);
}

Test(functional_test, same_n)
{
    const char *argv[] = {"./corewar", "-n", "56", "tests/files/bill.cor", "-n", "56", "tests/files/tyron.cor", NULL};

    cr_assert(corewar(7, argv) == SUCCESS);
}

Test(functional_test, different_n)
{
    const char *argv[] = {"./corewar", "-n", "100", "tests/files/pdd.cor", "-n", "56", "tests/files/bill.cor", NULL};

    cr_assert(corewar(7, argv) == SUCCESS);
}

Test(functional_test, dump)
{
    const char *argv[] = {"./corewar", "-dump", "500", "-n", "100", "tests/files/pdd.cor", "-n", "56", "tests/files/bill.cor", NULL};

    cr_assert(corewar(9, argv) == SUCCESS);
}
