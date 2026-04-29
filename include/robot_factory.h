/*
** EPITECH PROJECT, 2026
** G-CPE-200-MAR-2-1-robotfactory-5
** File description:
** robot_factory
*/

#ifndef ROBOT_FACTORY_H_
    #define ROBOT_FACTORY_H_

    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>

typedef struct header_info_s {
    char *name;
    char *comment;
} header_info_t;

typedef struct label_s {
    char *name;
    int address;
    struct label_s *next;
} label_t;

typedef struct arg_s {
    int type;
    int size;
    char *raw_value;
} arg_t;

typedef struct inst_s {
    char opcode;
    char coding_byte;
    int size;
    int address;
    int nbr_args;
    arg_t args[4];
    struct inst_s *next;
} inst_t;

typedef struct program_s {
    header_info_t header;
    char **body;
    int body_count;
    int prog_size;
    label_t *labels;
    inst_t *instructions;
} program_t;

char *clean_line(char *line);
int parse_header_line(char *line, program_t *prog);
int parse_body_line(char *line, program_t *prog);
char *parse_label(char *line, program_t *prog);
int parse_file(char *filepath, program_t *prog, char *line);
void free_program(program_t *prog);
void free_labels(label_t *labels);
void free_instructions(inst_t *insts);
int my_strlen(char *str);
int my_strcmp(char *s1, char *s2);
int my_strncmp(char *s1, char *s2, int n);
char *my_strdup(char *src);
int put_error(char *msg);
int is_label(char *str);
int check_instruction(char *line);
int write_cor_file(char *filepath, program_t *prog);

#endif
