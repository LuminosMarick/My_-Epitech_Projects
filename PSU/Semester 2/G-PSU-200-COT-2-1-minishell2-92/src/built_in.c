/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** Made By Ozy
*/

#include "../include/minishell.h"

char *get_home(char **env)
{
    int i = 0;

    while (env[i]) {
        if (my_strncmp(env[i], "HOME=", 5) == 0)
            return env[i] + 5;
        i++;
    }
    return NULL;
}

int builtin_cd(char **argv, char **env)
{
    char *path;

    if (!argv[1]) {
        path = get_home(env);
        if (!path) {
            write(2, "cd: HOME not set\n", 17);
            return 1;
        }
    } else {
        path = argv[1];
    }
    if (chdir(path) == -1) {
        perror("cd");
        return 1;
    }
    return 0;
}