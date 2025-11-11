#include "comandhandle.h"



int size_handle(char* args, struct Field* field, int* fieldCreated, int lineNum) {
    if (*fieldCreated) {
        printf("ERROR line %d: Field is already created!\n", lineNum);
        return 0;
    }
    int x, y = 0;
    int offset;
    sscanf(args, "%d%d%n", &x, &y, &offset);
    if (x < 10 || x > 100 || y < 10 || y > 100) {
        printf("ERROR line %d: \"CREATE\" - invalid field size or invalid arguments! (maximum size of the field: 100x100. minimum size of the field: 10x10)\n", lineNum);
        return 0;
    }
    init_field(field, x, y);
    *fieldCreated = 1;
    return 1;
}

int start_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before dino placement\n", lineNum);
        return 0;
    }
    if (*dinoPlaced) {
        printf("ERROR line %d: Dino is already on a field!\n", lineNum);
        return 0;
    }
    int x, y = 0;
    int offset;
    sscanf(args, "%d%d%n", &x, &y, &offset);

    if (x >= field->height || y >= field->width || x < 0 || y < 0) {
        printf("ERROR: attempt to initialize dino outside of the field\n");
        return 0;
    }
    init_dino(dino, field, x, y);
    *dinoPlaced = 1;
    return 1;
}

int move_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int offset;
    int correctDir = 0;
    sscanf(args, " %s%n", &argDir, &offset);
    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"MOVE\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }

    int check = dino_move(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;


}

int paint_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char color;
    int offset;
    sscanf(args, "%c%n", &color, &offset);
    if (strchr("abcdefghijklmnopqrstuvwxyz", color) == NULL) {
        printf("ERROR line %d: <%c> is not a symbol representing a color, use lowercase latin letters(a-z)! \n", lineNum, color);
        return 0;
    }
    dino_paint_tile(dino, field, color);
    return 1;
}

int jump_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int len;
    int offset;
    int correctDir = 0;
    sscanf(args, " %s%d%n", &argDir, &len, &offset);
    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }
    if (!correctDir) {
        printf("ERROR line %d: \"JUMP\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    dino_jump(dino, field, dir, len);
    return 1;
}

int dig_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"DIG\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_dig(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;

}

int mound_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"MOUND\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_mound(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;

}

int grow_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"GROW\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_grow(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;

}

int cut_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"CUT\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_cut(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;
}

int make_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"MAKE\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_make(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;
}

int push_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (!*fieldCreated) {
        printf("ERROR line %d: Field must be created before any commands!\n", lineNum);
        return 0;
    }
    if (!dinoPlaced) {
        printf("ERROR line %d: Dino must be placed before any dino involving commands!\n", lineNum);
        return 0;
    }
    char argDir[1024];
    Direction dir;
    int correctDir = 0;
    int offset;

    sscanf(args, " %s%n", &argDir, &offset);

    if (strcmp("UP", argDir) == 0) {
        dir = up;
        correctDir = 1;
    }
    if (strcmp("DOWN", argDir) == 0) {
        dir = down;
        correctDir = 1;
    }
    if (strcmp("LEFT", argDir) == 0) {
        dir = left;
        correctDir = 1;
    }
    if (strcmp("RIGHT", argDir) == 0) {
        dir = right;
        correctDir = 1;
    }

    if (!correctDir) {
        printf("ERROR line %d: \"PUSH\" wrong arguments, your args \"%s\" (Possible args: UP, DOWN, LEFT, RIGHT).  \n", lineNum, argDir);
        return 0;
    }
    int check = dino_push(dino, field, dir);
    if (check == 0) {
        return 0;
    }
    return 1;
}

int load_handle(char* args, struct Field* field, int* fieldCreated, int* dinoPlaced, int lineNum) {
    if (*fieldCreated) {
        printf("ERROR line %d: \"LOAD\"! can be used only before field creation!\n", lineNum);
        return 0;
    }
    char fileName[1024];
    int offset;
    sscanf(args, " %s%n", &fileName, &offset);
    int check = field_load(field, fileName);
    if (check == 0) {
        return 0;
    }
    return 1;
}

int exec_handle(char* args, struct Field* field, struct Dino* dino, int* fieldCreated, int* dinoPlaced, int lineNum, int recDepth) {
    char fileName[1024];
    int offset;
    sscanf(args, " %s%n", &fileName, &offset);
    int check = exec_file(fileName, field, dino, fieldCreated, dinoPlaced, lineNum, recDepth);
    if (check == 0) {
        return 0;
    }
    return 1;
}