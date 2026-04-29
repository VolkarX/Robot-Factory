/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** free_lists
*/

#include "../../include/robot_factory.h"
#include <stdlib.h>

void free_labels(label_t *labels)
{
    label_t *tmp = NULL;

    while (labels != NULL) {
        tmp = labels;
        labels = labels->next;
        if (tmp->name != NULL)
            free(tmp->name);
        free(tmp);
    }
}

static void free_args(inst_t *tmp)
{
    int i = 0;

    while (i < tmp->nbr_args) {
        if (tmp->args[i].raw_value != NULL)
            free(tmp->args[i].raw_value);
        i++;
    }
}

void free_instructions(inst_t *insts)
{
    inst_t *tmp = NULL;

    while (insts != NULL) {
        tmp = insts;
        insts = insts->next;
        free_args(tmp);
        free(tmp);
    }
}
