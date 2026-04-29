/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** free_program
*/

#include "../../include/robot_factory.h"
#include <stddef.h>

void free_program(program_t *prog)
{
    int i = 0;

    if (prog == NULL)
        return;
    if (prog->header.name != NULL)
        free(prog->header.name);
    if (prog->header.comment != NULL)
        free(prog->header.comment);
    free_labels(prog->labels);
    free_instructions(prog->instructions);
    while (prog->body != NULL && i < prog->body_count) {
        free(prog->body[i]);
        i++;
    }
    if (prog->body != NULL)
        free(prog->body);
    free(prog);
}
