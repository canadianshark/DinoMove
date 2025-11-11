#pragma once
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dino.h"
#include "field.h"
#include "codproc.h"




int size_handle(char* args, struct Field* field, int* fieldCreated, int lineNum);

int start_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int move_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int paint_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int jump_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int dig_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int mound_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int grow_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int cut_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int make_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int push_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum);

int load_handle(char* args, struct Field* field, int* fieldCreated, int* dinoPlaced, int lineNum);

int exec_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth);