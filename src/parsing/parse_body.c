/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** parse_body
*/

#include "../../include/robot_factory.h"

int parse_body_line(char *line, program_t *prog)
{
    char *inst_line = NULL;

    if (line == NULL || prog == NULL)
        return 84;
    if (line[0] == '\0')
        return 0;
    if (my_strncmp(line, ".name", 5) == 0)
        return 0;
    if (my_strncmp(line, ".comment", 8) == 0)
        return 0;
    inst_line = parse_label(line, prog);
    if (inst_line == NULL || inst_line[0] == '\0')
        return 0;
    if (check_instruction(inst_line) == 84)
        return 84;
    prog->body[prog->body_count] = my_strdup(line);
    if (prog->body[prog->body_count] == NULL)
        return 84;
    prog->body_count++;
    return 0;
}
