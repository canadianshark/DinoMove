#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Field {
    char** tiles;
    char** colors;
    int width;
    int height;
};
int init_field(struct Field*, int, int);

void print_field(struct Field*);

void clear_field(struct Field* field);

void clear_tile(struct Field*, int, int);

int field_load(struct Field* field, char* filename);