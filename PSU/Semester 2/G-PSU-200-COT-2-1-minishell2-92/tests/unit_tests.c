/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** Made By Ozy
*/

#include "../include/minishell.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

Test(utils, my_strlen_basic)
{
    cr_assert_eq(my_strlen("hello"), 5);
    cr_assert_eq(my_strlen(""), 0);
}

Test(utils, my_strlen_null)
{
    cr_assert_eq(my_strlen(NULL), 0);
}

Test(utils, my_strcmp_basic)
{
    cr_assert_eq(my_strcmp("abc", "abc"), 0);
    cr_assert(my_strcmp("abc", "abd") < 0);
    cr_assert(my_strcmp("abd", "abc") > 0);
}

Test(utils, my_strncmp_basic)
{
    cr_assert_eq(my_strncmp("hello", "he", 2), 0);
    cr_assert(my_strncmp("hello", "hi", 2) < 0);
}

Test(utils, my_strcpy_basic)
{
    char dest[10];

    my_strcpy(dest, "hi");
    cr_assert_str_eq(dest, "hi");
}

Test(utils, my_strcat_basic)
{
    char dest[20] = "hello";

    my_strcat(dest, " world");
    cr_assert_str_eq(dest, "hello world");
}

Test(utils, my_strdup_basic)
{
    char *s = my_strdup("test");

    cr_assert_str_eq(s, "test");
    free(s);
}

Test(utils, parse_line_basic)
{
    char line[] = "ls -l /tmp";
    char **argv = parse_line(line);

    cr_assert_str_eq(argv[0], "ls");
    cr_assert_str_eq(argv[1], "-l");
    cr_assert_str_eq(argv[2], "/tmp");
    cr_assert_null(argv[3]);
    free_argv(argv);
}

Test(utils, parse_line_empty)
{
    char line[] = "";
    char **argv = parse_line(line);

    cr_assert(argv == NULL || argv[0] == NULL);
    free_argv(argv);
}

Test(utils, find_command_valid)
{
    char *env[] = {"PATH=/bin:/usr/bin", NULL};
    char *cmd = find_command("ls", env);

    cr_assert_not_null(cmd);
    free(cmd);
}

Test(utils, find_command_invalid)
{
    char *env[] = {"PATH=/bin:/usr/bin", NULL};
    char *cmd = find_command("nonexistentcmd", env);

    cr_assert_null(cmd);
}

Test(utils, get_path_env_basic)
{
    char *env[] = {"USER=test", "PATH=/bin:/usr/bin", NULL};
    char *path = get_path_env(env);

    cr_assert_str_eq(path, "/bin:/usr/bin");
}

Test(utils, get_path_env_not_found)
{
    char *env[] = {"USER=test", NULL};
    char *path = get_path_env(env);

    cr_assert_null(path);
}