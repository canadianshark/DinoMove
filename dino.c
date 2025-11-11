#include "dino.h"
#include "field.h"
#include <stdio.h>
#include <string.h>


void init_dino(struct Dino* dino, struct Field* field, int x, int y) {
    dino->x = x;
    dino->y = y;
    dino->ch = '#';
    field->tiles[x][y] = dino->ch;
}

int update_dino_position(struct Dino* dino, struct Field* field) {
    field->tiles[dino->x][dino->y] = dino->ch;
}


int dino_move(struct Dino* dino, struct Field* field, Direction dir) {
    int newX, newY;
    switch (dir) {
    case 0:
        //up
        newX = dino->x - 1;
        newX = newX < 0 ? field->height - 1 : newX;
        newY = dino->y;
        break;

    case 1:
        //down
        newX = dino->x + 1;
        newX = newX > field->height - 1 ? 0 : newX;
        newY = dino->y;
        break;

    case 2:
        //left
        newY = dino->y - 1;
        newY = newY < 0 ? field->width - 1 : newY;
        newX = dino->x;
        break;

    case 3:
        //right
        newY = dino->y + 1;
        newY = newY > field->width - 1 ? 0 : newY;
        newX = dino->x;
        break;





    }
    switch (field->tiles[newX][newY]) {
    case '%':
        printf("ERROR: Dino fell into the pit!\n");
        return 0;
    case '^':
        printf("WARNING: Dino bumped into the mountain, \"MOVE\" ignored!\n");
        return 1;

    case '&':
        printf("WARNING: Dino bumped into the tree, \"MOVE\" ignored!\n");
        return 1;

    }
    clear_tile(field, dino->x, dino->y);
    dino->x = newX;
    dino->y = newY;
    update_dino_position(dino, field);
    return 1;

}

int dino_paint_tile(struct Dino* dino, struct Field* field, char color) {
    field->colors[dino->x][dino->y] = color;

}

int dino_jump(struct Dino* dino, struct Field* field, Direction dir, int len) {
    int newX = dino->x;
    int newY = dino->y;
    for (int n = 0; n <= len; n++) {
        switch (dir) {
        case 0:
            newX -= 1;
            break;
        case 1:
            newX += 1;
            break;
        case 2:
            newY -= 1;
            break;
        case 3:
            newY += 1;
            break;

        }
        if (newX < 0) {
            newX = field->height - 1;
        }
        if (newX > field->height - 1) {
            newX = 0;
        }
        if (newY < 0) {
            newY = field->width - 1;
        }
        if (newY > field->width - 1) {
            newY = 0;
        }
        if (field->tiles[newX][newY] == '^' || field->tiles[newX][newY] == '&') {
            printf("ERROR: Dino hit a %s during the jump!\n", field->tiles[newX][newY] == '^' ? "mountain" : "tree");
            switch (dir) {
            case 0:
                newX += 1;
                break;
            case 1:
                newX -= 1;
                break;
            case 2:
                newY += 1;
                break;
            case 3:
                newY -= 1;
                break;

            }
            break;
        }
    }
    if (field->tiles[newX][newY] == '%') {
        printf("ERROR: Dino jumped into the pit!\n");
        return 0;
    }
    clear_tile(field, dino->x, dino->y);
    dino->x = newX;
    dino->y = newY;
    update_dino_position(dino, field);
    return 1;
}

int dino_dig(struct Dino* dino, struct Field* field, Direction dir) {
    int xPit, yPit;
    switch (dir) {
    case 0:
        xPit = dino->x - 1;
        yPit = dino->y;
        break;


    case 1:
        xPit = dino->x + 1;
        yPit = dino->y;
        break;
    case 2:
        xPit = dino->x;
        yPit = dino->y - 1;
        break;

    case 3:
        xPit = dino->x;
        yPit = dino->y + 1;
        break;

    }
    if (xPit < 0 || yPit < 0 || xPit > field->height - 1 || yPit > field->width - 1) {
        printf("WARNING: \"DIG\" ignored, unable to dig, chosen place is out of bounds\n");
        return 1;
    }
    switch (field->tiles[xPit][yPit]) {
    case '^':
        field->tiles[xPit][yPit] = field->colors[xPit][yPit];
        return 1;
        break;
    default:
        if (field->tiles[xPit][yPit] == '_' || strchr("abcdefghijklmnopqrstuvwxyz", field->tiles[xPit][yPit]) != NULL) {
            field->tiles[xPit][yPit] = '%';
            return 1;
            break;
        }
        else {
            printf("WARNING: \"DIG\" ignored, chosen place is obstructed! (Digging is possible on a empty space \"_\", colored cell \"a-z\" or a mountain \"^\")");
            return 1;
        }
    }

}

int dino_mound(struct Dino* dino, struct Field* field, Direction dir) {
    int xMou, yMou;
    switch (dir) {
    case 0:
        xMou = dino->x - 1;
        yMou = dino->y;
        break;


    case 1:
        xMou = dino->x + 1;
        yMou = dino->y;
        break;
    case 2:
        xMou = dino->x;
        yMou = dino->y - 1;
        break;

    case 3:
        xMou = dino->x;
        yMou = dino->y + 1;
        break;

    }
    if (xMou < 0 || yMou < 0 || xMou > field->height - 1 || yMou > field->width - 1) {
        printf("ERROR: Unable to mound, chosen place is out of bounds\n");
        return 1;
    }
    switch (field->tiles[xMou][yMou]) {
    case '%':
        field->tiles[xMou][yMou] = field->colors[xMou][yMou];
        return 1;
        break;
    default:
        if (field->tiles[xMou][yMou] == '_' || strchr("abcdefghijklmnopqrstuvwxyz", field->tiles[xMou][yMou]) != NULL) {
            field->tiles[xMou][yMou] = '^';
            return 1;
            break;
        }
        else {
            printf("WARNING: \"MOUND\" ignored, chosen place is obstructed! (MOUNDING is possible on a empty space \"_\", colored cell \"a-z\" or a mountain \"^\")\n");
            return 1;
        }
    }
}

int dino_grow(struct Dino* dino, struct Field* field, Direction dir) {
    int xTree, yTree;
    switch (dir) {
    case 0:
        xTree = dino->x - 1;
        yTree = dino->y;
        break;


    case 1:
        xTree = dino->x + 1;
        yTree = dino->y;
        break;
    case 2:
        xTree = dino->x;
        yTree = dino->y - 1;
        break;

    case 3:
        xTree = dino->x;
        yTree = dino->y + 1;
        break;

    }
    if (xTree < 0 || yTree < 0 || xTree > field->height - 1 || yTree > field->width - 1) {
        printf("ERROR: Unable to grow, chosen place is out of bounds\n");
        return 1;
    }
    if (field->tiles[xTree][yTree] == '_' || strchr("abcdefghijklmnopqrstuvwxyz", field->tiles[xTree][yTree]) != NULL) {
        field->tiles[xTree][yTree] = '&';
        return 1;
    }
    else {
        printf("WARNING: \"GROW\" ignored, chosen place is obstructed! (Growing a tree is possible on a empty space \"_\", colored cell \"a-z\" or a mountain \"^\")\n");
        return 1;
    }
}

int dino_cut(struct Dino* dino, struct Field* field, Direction dir) {
    int xCut, yCut;
    switch (dir) {
    case 0:
        xCut = dino->x - 1;
        yCut = dino->y;
        break;


    case 1:
        xCut = dino->x + 1;
        yCut = dino->y;
        break;
    case 2:
        xCut = dino->x;
        yCut = dino->y - 1;
        break;

    case 3:
        xCut = dino->x;
        yCut = dino->y + 1;
        break;

    }
    if (xCut < 0 || yCut < 0 || xCut > field->height - 1 || yCut > field->width - 1) {
        printf("WARNING: \"CUT\" ingored, chosen place is out of bounds\n");
        return 1;
    }
    if (field->tiles[xCut][yCut] == '&') {
        clear_tile(field, xCut, yCut);
        return 1;
    }
    else {
        printf("WARNING: \"CUT\" ignored, chosen place does not contain a tree!\n");
        return 1;
    }

}

int dino_make(struct Dino* dino, struct Field* field, Direction dir) {
    int xRock, yRock;
    switch (dir) {
    case 0:
        xRock = dino->x - 1;
        yRock = dino->y;
        break;


    case 1:
        xRock = dino->x + 1;
        yRock = dino->y;
        break;
    case 2:
        xRock = dino->x;
        yRock = dino->y - 1;
        break;

    case 3:
        xRock = dino->x;
        yRock = dino->y + 1;
        break;

    }
    if (xRock < 0 || yRock < 0 || xRock > field->height - 1 || yRock > field->width - 1) {
        printf("WARNING: \"MAKE\" ingored, chosen place is out of bounds\n");
        return 1;
    }
    if (field->tiles[xRock][yRock] == '_' || strchr("abcdefghijklmnopqrstuvwxyz", field->tiles[xRock][yRock]) != NULL) {
        field->tiles[xRock][yRock] = '@';
        return 1;
    }
    else {
        printf("WARNING: \"MAKE\" ignored, chosen place is obstructed! (Making a rock is possible on a empty space \"_\" or colored cell \"a-z\"\n");
        return 1;
    }

}

int dino_push(struct Dino* dino, struct Field* field, Direction dir) {
    int xPush, yPush;
    int newX, newY;
    switch (dir) {
    case 0:
        xPush = dino->x - 1;
        yPush = dino->y;
        newX = xPush - 1;
        newY = yPush;
        break;


    case 1:
        xPush = dino->x + 1;
        yPush = dino->y;
        newX = xPush + 1;
        newY = yPush;
        break;
    case 2:
        xPush = dino->x;
        yPush = dino->y - 1;
        newX = xPush;
        newY = yPush - 1;
        break;

    case 3:
        xPush = dino->x;
        yPush = dino->y + 1;
        newX = xPush;
        newY = yPush + 1;
        break;

    }
    if (xPush < 0 || yPush < 0 || xPush > field->height - 1 || yPush > field->width - 1) {
        printf("WARNING: \"PUSH\" ingored, chosen place is out of bounds\n");
        return 1;
    }
    if (field->tiles[xPush][yPush] == '@') {
        if (newX < 0 || newY < 0 || newX > field->height - 1 || newY > field->width - 1) {
            printf("WARNING: \"PUSH\" ingored, rocks can be pushed out of the field\n");
            return 1;
        }
        if (field->tiles[newX][newY] == '%') {
            clear_tile(field, xPush, yPush);
            clear_tile(field, newX, newY);
            return 1;
        }
        if (field->tiles[newX][newY] == '_' || strchr("abcdefghijklmnopqrstuvwxyz", field->tiles[newX][newY]) != NULL) {
            clear_tile(field, xPush, yPush);
            field->tiles[newX][newY] = '@';

        }
        else {
            printf("WARNING: \"PUSH\" ingored, pushing wasn't possible, next cell is obstructed\n");
            return 1;
        }
    }
    else {
        printf("WARNING: \"PUSH\" ignored! No rock to push!\n");
        return 1;
    }
}