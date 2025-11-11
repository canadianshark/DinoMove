#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "codproc.h"
#include "dino.h"
#include "Terminal.h"



int main(int argn, char* args[]) {

    int interval = 1;
    int visOn = 1;
    int saveOn = 1;

    if (argn < 3) {
        printf("Too few arguments!\n");
        return 0;
    }
    if (argn > 3) {
        handle_options(args, &interval, &visOn, &saveOn);
    }


    FILE* code_file = fopen(args[1], "r");
    FILE* res_file = fopen(args[2], "w");

    if (code_file == NULL) {
        printf("Unable to open file %s", args[1]);
        return 0;
    }
    if (res_file == NULL) {
        printf("Unable to open file %s", args[2]);
        return 0;
    }
    char str[1024];
    

    struct Field field;
    struct Dino dino;

    int fieldCreated = 0;
    int dinoPlaced = 0;
    int lineNum = 1;

    while (fgets(str, sizeof(str), code_file) != NULL) {
        if (str[0] == '\n') {
            break;
        }

        int check = parse_command(str, &field, &dino, &fieldCreated, &dinoPlaced, lineNum);
        if (check == 0) {
            return 0;
        }
        lineNum++;
        if (fieldCreated && visOn) {
            visualize(&field, interval);
       }

    }
    if (visOn) {
        print_field(&field);
    }
    if (saveOn) {
        field_save(&field, res_file);
    }
   

    clear_field(&field);
    fclose(code_file);
    fclose(res_file);
    return 0;
}