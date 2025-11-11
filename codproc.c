#include "codproc.h"
#include "comandhandle.h"

int parse_command(char* const str, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    char* value = calloc(1024, sizeof(char));
    char* p = str;
    int offset = 0;
    sscanf(p, "%s %n", value, &offset);
    p += offset;


    if (str[0] == '\0' || str[0] == '\n') {
        free(value);
        return 1;
    }
    switch (str[0]) {
    case '/':
        if (str[1] != '/') {
            printf("Error line %d :\"%c%c\" is unknown, comments should start with \"//\"! \n", lineNum, value[0], value[1]);
            free(value);
            return 0;

        }
        free(value);
        return 1;
        break;


    case ' ':
        printf("Error line %d : Spaces before commands are not allowed! \n", lineNum);
        free(value);
        return 0;
        break;

    }

    if (strcmp(value, "SIZE") == 0) {
        int check = size_handle(p, field, fieldCreated, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "START") == 0) {
        int check = start_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MOVE") == 0) {
        int check = move_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "PAINT") == 0) {
        int check = paint_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "JUMP") == 0) {
        int check = jump_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "DIG") == 0) {
        int check = dig_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MOUND") == 0) {
        int check = mound_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "GROW") == 0) {
        int check = grow_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "CUT") == 0) {
        int check = cut_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MAKE") == 0) {
        int check = make_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "PUSH") == 0) {
        int check = push_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "LOAD") == 0) {
        int check = load_handle(p, field, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "EXEC") == 0) {
        int check = exec_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum, 0);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }

    printf("Error line %d : \"%s\" is unknown command! \n", lineNum, value);
    return 0;

}

int parse_command_exec(char* const str, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth) {
    char* value = calloc(1024, sizeof(char));
    char* p = str;
    int offset = 0;
    sscanf(p, "%s %n", value, &offset);
    p += offset;


    if (str[0] == '\0' || str[0] == '\n') {
        free(value);
        return 1;
    }
    switch (str[0]) {
    case '/':
        if (str[1] != '/') {
            printf("Error line %d :\"%c%c\" is unknown, comments should start with \"//\"! \n", lineNum, value[0], value[1]);
            free(value);
            return 0;

        }
        free(value);
        return 1;
        break;


    case ' ':
        printf("Error line %d : Spaces before commands are not allowed! \n", lineNum);
        free(value);
        return 0;
        break;

    }

    if (strcmp(value, "SIZE") == 0) {
        int check = size_handle(p, field, fieldCreated, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "START") == 0) {
        int check = start_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MOVE") == 0) {
        int check = move_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "PAINT") == 0) {
        int check = paint_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "JUMP") == 0) {
        int check = jump_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "DIG") == 0) {
        int check = dig_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MOUND") == 0) {
        int check = mound_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "GROW") == 0) {
        int check = grow_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "CUT") == 0) {
        int check = cut_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "MAKE") == 0) {
        int check = make_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "PUSH") == 0) {
        int check = push_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "LOAD") == 0) {
        int check = load_handle(p, field, fieldCreated, dinoPlaced, lineNum);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }
    if (strcmp(value, "EXEC") == 0) {
        if (recDepth > 10) {
            printf("Error line %d : Recursion depth of more than 10 in EXEC is not allowed! \n", lineNum);
            free(value);
            return 0;
        }
        int check = exec_handle(p, field, dino, fieldCreated, dinoPlaced, lineNum, recDepth + 1);
        free(value);
        if (check == 0) {
            return 0;
        }
        return 1;
    }

    printf("Error line %d : \"%s\" is unknown command! \n", lineNum, value);
    return 0;

}


int exec_file(char* filename, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth) {
    FILE* code_file = fopen(filename, "r");
    char str[1024];
    int innerLineNum = 1;


    if (code_file == NULL) {
        printf("ERROR line %d: EXEC nable to open file %s\n", filename, lineNum);
        return 0;
    }
    while (fgets(str, sizeof(str), code_file) != NULL) {
        if (str[0] == '\n') {
            break;
        }

        int check = parse_command_exec(str, field, dino, fieldCreated, dinoPlaced, lineNum, recDepth);
        printf("%d", recDepth);
        if (check == 0) {
            if (recDepth == 0) {
                printf("Error occured in EXEC file(%d line inside of the file)!\n", innerLineNum);
            }
            Sleep(1000);
            return 0;
        }
        lineNum++;
        print_field(field);
        Sleep(1000);
        system("cls");


    }
    fclose(code_file);
    return 0;
}