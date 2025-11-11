#pragma once 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dino.h"
#include "field.h"
#include <windows.h>

int parse_command(char* const, struct Field*, struct Dino*, int*, int*, int);

// это тот же самый parse command но с глубиной рекурсий для exec. P. S. мне очень стыдно за костыли, но время поджимает
int parse_command_exec(char* const str, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth);

int exec_file(char* filename, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth);


