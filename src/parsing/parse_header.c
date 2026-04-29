/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** parse_header
*/

#include "../../include/robot_factory.h"
#include "../../include/op.h"

static char *fill_value(char *line, int start, int end)
{
    char *val = malloc(sizeof(char) * (end - start + 1));
    int i = 0;

    if (val == NULL)
        return NULL;
    while (start < end) {
        val[i] = line[start];
        i++;
        start++;
    }
    val[i] = '\0';
    return val;
}

static char *extract_between_quotes(char *line, int start, int end)
{
    while (line[start] && line[start] != '"')
        start++;
    if (line[start] != '"')
        return NULL;
    start++;
    end = start;
    while (line[end] && line[end] != '"')
        end++;
    if (line[end] != '"' || line[end + 1] != '\0')
        return NULL;
    return fill_value(line, start, end);
}

static int parse_name(char *line, program_t *prog)
{
    int start = 0;
    int end = 0;

    if (prog->header.name != NULL)
        return 84;
    prog->header.name = extract_between_quotes(line, start, end);
    if (prog->header.name == NULL)
        return 84;
    if (my_strlen(prog->header.name) > PROG_NAME_LENGTH)
        return put_error("Error: Name too long\n");
    return 1;
}

static int parse_comment(char *line, program_t *prog)
{
    int start = 0;
    int end = 0;

    if (prog->header.comment != NULL)
        return 84;
    prog->header.comment = extract_between_quotes(line, start, end);
    if (prog->header.comment == NULL)
        return 84;
    if (my_strlen(prog->header.comment) > COMMENT_LENGTH)
        return put_error("Error: Comment too long\n");
    return 1;
}

int parse_header_line(char *line, program_t *prog)
{
    if (my_strncmp(line, ".name", 5) == 0)
        return parse_name(line, prog);
    if (my_strncmp(line, ".comment", 8) == 0)
        return parse_comment(line, prog);
    return 0;
}
