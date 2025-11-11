#pragma once 
#include "field.h"
struct Dino {
    int x, y;
    char ch;
};
typedef enum {
    up = 0,
    down,
    left,
    right,


} Direction;


void init_dino(struct Dino*, struct Field*, int x, int y);


int update_dino_position(struct Dino*, struct Field*);


int dino_move(struct Dino*, struct Field*, Direction);

int dino_paint_tile(struct Dino*, struct Field*, char);

int dino_jump(struct Dino*, struct Field*, Direction, int);

int dino_dig(struct Dino* dino, struct Field* field, Direction dir);

int dino_mound(struct Dino* dino, struct Field* field, Direction dir);

int dino_grow(struct Dino* dino, struct Field* field, Direction dir);

int dino_cut(struct Dino* dino, struct Field* field, Direction dir);

int dino_make(struct Dino* dino, struct Field* field, Direction dir);

int dino_push(struct Dino* dino, struct Field* field, Direction dir);