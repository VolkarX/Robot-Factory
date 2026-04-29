/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** utils
*/

#include "../include/robot_factory.h"
#include <stddef.h>

int my_strlen(char *str)
{
    int i = 0;

    if (str == NULL)
        return 0;
    while (str[i] != '\0')
        i++;
    return i;
}

int my_strcmp(char *s1, char *s2)
{
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return s1[i] - s2[i];
        i++;
    }
    return s1[i] - s2[i];
}

int my_strncmp(char *s1, char *s2, int n)
{
    int i = 0;

    while (i < n && s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return s1[i] - s2[i];
        i++;
    }
    if (i == n)
        return 0;
    return s1[i] - s2[i];
}

char *my_strdup(char *src)
{
    char *dest = NULL;
    int len = my_strlen(src);
    int i = 0;

    dest = malloc(sizeof(char) * (len + 1));
    if (dest == NULL)
        return NULL;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

int put_error(char *msg)
{
    write(2, msg, my_strlen(msg));
    return 84;
}
