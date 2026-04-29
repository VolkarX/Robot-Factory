/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** TEST
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "../include/robot_factory.h"
#include "../include/op.h"

void write_big_endian_int(int fd, int value)
{
    unsigned char bytes[4];

    bytes[0] = (value >> 24) & 0xFF;
    bytes[1] = (value >> 16) & 0xFF;
    bytes[2] = (value >> 8) & 0xFF;
    bytes[3] = value & 0xFF;
    write(fd, bytes, 4);
}

void write_padded_string(int fd, char *str, int size)
{
    char zero = 0;
    int i = 0;
    int name_len = my_strlen(str);

    while (i < size) {
        if (i < name_len)
            write(fd, &str[i], 1);
        else
            write(fd, &zero, 1);
        i++;
    }
}

char *get_output_name(char *filepath)
{
    int len = my_strlen(filepath);
    char *name = malloc(sizeof(char) * (len + 3));
    int i = 0;

    if (name == NULL)
        return NULL;
    while (filepath[i] != '\0') {
        name[i] = filepath[i];
        i++;
    }
    name[i] = '\0';
    if (len >= 2 && filepath[len - 2] == '.' && filepath[len - 1] == 's') {
        name[len - 1] = 'c';
        name[len] = 'o';
        name[len + 1] = 'r';
        name[len + 2] = '\0';
    }
    return name;
}

static int write_header(int fd, program_t *prog)
{
    write_big_endian_int(fd, COREWAR_EXEC_MAGIC);
    write_padded_string(fd, prog->header.name, PROG_NAME_LENGTH);
    write_big_endian_int(fd, 0);
    write_big_endian_int(fd, 0);
    write_padded_string(fd, prog->header.comment, COMMENT_LENGTH);
    write_big_endian_int(fd, 0);
    return 0;
}

int write_cor_file(char *filepath, program_t *prog)
{
    char *output = get_output_name(filepath);
    int fd = 0;

    if (output == NULL)
        return 84;
    fd = open(output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        free(output);
        return 84;
    }
    write_header(fd, prog);
    free(output);
    close(fd);
    return 0;
}
