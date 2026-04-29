/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** main
*/

#include "../include/robot_factory.h"
#include <unistd.h>
#include <stdlib.h>

static void print_help(void)
{
    write(1, "USAGE\n", 6);
    write(1, "./robot-factory file_name[.s]\n", 30);
    write(1, "DESCRIPTION\n", 12);
    write(1, "file_name file in assembly language to be converted into ", 58);
    write(1, "file_name.cor, an executable in the Virtual Machine.\n", 53);
}

static int run_program(char *filepath)
{
    program_t *prog = malloc(sizeof(program_t));
    char *line = NULL;

    if (prog == NULL)
        return 84;
    if (parse_file(filepath, prog, line) == 84) {
        free_program(prog);
        return 84;
    }
    if (write_cor_file(filepath, prog) == 84) {
        free_program(prog);
        return 84;
    }
    free_program(prog);
    return 0;
}

int main(int ac, char **av)
{
    if (ac != 2)
        return 84;
    if (my_strcmp(av[1], "-h") == 0) {
        print_help();
        return 0;
    }
    return run_program(av[1]);
}
