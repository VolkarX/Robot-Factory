/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** check_op
*/

#include "../../include/robot_factory.h"
#include <string.h>
#include "../../include/op.h"
#include <stdlib.h>

static int check_register(char *arg)
{
    int reg_num = 0;

    if (arg[0] != 'r')
        return 84;
    reg_num = atoi(arg + 1);
    if (reg_num < 1 || reg_num > REG_NUMBER)
        return 84;
    return 0;
}

static int validate_arg_type(char *arg, args_type_t authorized)
{
    if (arg[0] == 'r') {
        if (!(authorized & T_REG))
            return 84;
        return check_register(arg);
    }
    if (arg[0] == DIRECT_CHAR) {
        if (!(authorized & T_DIR))
            return 84;
        return 0;
    }
    if (!(authorized & T_IND))
        return 84;
    return 0;
}

static int validate_all_args(const op_t *op)
{
    int count = 0;
    char *arg = strtok(NULL, " \t,");

    while (arg != NULL) {
        if (count >= op->nbr_args)
            return 84;
        if (validate_arg_type(arg, op->type[count]) == 84)
            return 84;
        count++;
        arg = strtok(NULL, " \t,");
    }
    if (count != op->nbr_args)
        return 84;
    return 0;
}

static char *skip_label(char *mnemo)
{
    char *tmp = mnemo;

    while (*tmp != '\0' && *tmp != LABEL_CHAR)
        tmp++;
    if (*tmp == LABEL_CHAR) {
        tmp++;
        while (*tmp == ' ' || *tmp == '\t')
            tmp++;
        if (*tmp == '\0')
            return NULL;
        return tmp;
    }
    return mnemo;
}

static int find_instruction(char *mnemo)
{
    int i = 0;

    while (op_tab[i].mnemonique != 0) {
        if (my_strcmp(mnemo, op_tab[i].mnemonique) == 0)
            return i;
        i++;
    }
    return -1;
}

static int get_instruction_result(char *copy)
{
    char *mnemo = strtok(copy, " \t");
    int index = 0;

    if (mnemo == NULL)
        return 0;
    mnemo = skip_label(mnemo);
    if (mnemo == NULL)
        return 0;
    index = find_instruction(mnemo);
    if (index == -1)
        return 84;
    return validate_all_args(&op_tab[index]);
}

int check_instruction(char *line)
{
    char *copy = my_strdup(line);
    int result = 0;

    if (copy == NULL)
        return 84;
    result = get_instruction_result(copy);
    free(copy);
    return result;
}
