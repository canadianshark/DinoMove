#pragma once
#include <Windows.h>
#include "field.h"
#include "dino.h"


void visualize(struct Field* field, int interval);

void handle_options(char* args[], int* inter, int* visOn, int* saveOn);

int field_save(struct Field* field, FILE* output);



