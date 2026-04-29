/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** clean_line
*/

#include "../../include/robot_factory.h"
#include <stddef.h>

static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

static int get_start(char *line)
{
    int i = 0;

    while (line[i] != '\0' && is_space(line[i]))
        i++;
    return i;
}

static int get_end(char *line)
{
    int i = my_strlen(line) - 1;

    while (i >= 0 && is_space(line[i]))
        i--;
    return i;
}

static int get_comment_end(char *line, int start, int end)
{
    int i = start;

    while (i <= end) {
        if (line[i] == '#')
            return i - 1;
        i++;
    }
    return end;
}

static char *fill_clean_line(char *line, int start, int end)
{
    char *clean = malloc(sizeof(char) * (end - start + 2));
    int i = 0;

    if (clean == NULL)
        return NULL;
    while (start <= end) {
        clean[i] = line[start];
        start++;
        i++;
    }
    clean[i] = '\0';
    return clean;
}

char *clean_line(char *line)
{
    int start = get_start(line);
    int end = get_end(line);

    if (start > get_comment_end(line, start, end))
        return my_strdup("");
    end = get_comment_end(line, start, end);
    while (end >= start && is_space(line[end]))
        end--;
    if (start > end)
        return my_strdup("");
    return fill_clean_line(line, start, end);
}
