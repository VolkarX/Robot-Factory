/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** add_label
*/

#include "../../include/robot_factory.h"
#include "../../include/op.h"

static void append_label(program_t *prog, char *name)
{
    label_t *new_node = malloc(sizeof(label_t));
    label_t *tmp = prog->labels;

    if (new_node == NULL)
        return;
    new_node->name = name;
    new_node->address = prog->prog_size;
    new_node->next = NULL;
    if (tmp == NULL) {
        prog->labels = new_node;
        return;
    }
    while (tmp->next != NULL)
        tmp = tmp->next;
    tmp->next = new_node;
}

static char *extract_label_name(char *line, int len)
{
    char *name = malloc(sizeof(char) * (len + 1));
    int i = 0;

    if (name == NULL)
        return NULL;
    while (i < len) {
        name[i] = line[i];
        i++;
    }
    name[i] = '\0';
    return name;
}

char *parse_label(char *line, program_t *prog)
{
    int i = 0;
    char *name = NULL;

    while (line[i] && line[i] != ' ' && line[i] != '\t'
        && line[i] != LABEL_CHAR)
        i++;
    if (line[i] == LABEL_CHAR) {
        name = extract_label_name(line, i);
        if (name != NULL)
            append_label(prog, name);
        i++;
        while (line[i] == ' ' || line[i] == '\t')
            i++;
        return &line[i];
    }
    return line;
}
