/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** parse_file
*/

#include "../../include/robot_factory.h"

static int handle_line(char *line, program_t *prog)
{
    char *cleaned = clean_line(line);
    int result = 0;

    if (cleaned == NULL)
        return 84;
    result = parse_header_line(cleaned, prog);
    if (result == 0)
        result = parse_body_line(cleaned, prog);
    free(cleaned);
    return result;
}

void init_program(program_t *prog)
{
    int i = 0;

    prog->header.name = NULL;
    prog->header.comment = NULL;
    prog->body_count = 0;
    prog->prog_size = 0;
    prog->labels = NULL;
    prog->instructions = NULL;
    prog->body = malloc(sizeof(char *) * 1024);
    if (prog->body == NULL)
        return;
    while (i < 1024) {
        prog->body[i] = NULL;
        i++;
    }
}

static int close_and_error(FILE *file)
{
    fclose(file);
    return 84;
}

int parse_file(char *filepath, program_t *prog, char *line)
{
    FILE *file = fopen(filepath, "r");
    size_t len = 0;

    if (!file || !prog)
        return 84;
    init_program(prog);
    if (!prog->body)
        return close_and_error(file);
    while (getline(&line, &len, file) != -1)
        if (handle_line(line, prog) == 84) {
            free(line);
            fclose(file);
            return 84;
        }
    free(line);
    fclose(file);
    return (!prog->header.name || !prog->header.comment) ? 84 : 0;
}
