#include "field.h"

int init_field(struct Field* field, int w, int h)
{
    field->width = w;
    field->height = h;
    char** rows = calloc(w, sizeof(char*));
    char** colorRows = calloc(w, sizeof(char*));
    if (rows == NULL || colorRows == NULL) {
        return 0;
    }
    for (int i = 0; i < w; ++i) {
        rows[i] = calloc(h, sizeof(char));
        colorRows[i] = calloc(h, sizeof(char));


        if (rows[i] == NULL) {
            for (int j = 0; j < i; ++j) {
                free(rows[j]);
            }
            free(rows);
            return 0;
        }
    }

    for (int i = 0; i < w; ++i) {
        for (int j = 0; j < h; ++j) {
            rows[i][j] = '_';
            colorRows[i][j] = '_';
        }
    }
    field->tiles = rows;
    field->colors = colorRows;

    return 1;
}

void clear_field(struct Field* field) {
    for (int i = 0; i < field->height; ++i) {
        free(field->tiles[i]);
        free(field->colors[i]);



    }
    free(field->tiles);
    free(field->colors);

}

void print_field(struct Field* field)
{
    for (int i = 0; i < field->width; ++i) {
        for (int j = 0; j < field->height; ++j) {
            printf("%c", field->tiles[i][j]);
        }
        printf("\n");
    }
}

void clear_tile(struct Field* field, int x, int y)
{

    field->tiles[x][y] = field->colors[x][y];

}

int field_load(struct Field* field, char* filename) {
    FILE* fieldFile = fopen(filename, "r");
    if (fieldFile == NULL) {
        printf("ERROR: \"LOAD\" unable to load a file");
        return 0;
    }

    char str[1024];
    field->height = 0;
    field->width = 0;
    field->tiles = NULL;
    int dinoOnField = 0;

    while (fgets(str, sizeof(str), fieldFile) != NULL) {
        int lenOfLine = 0;
        for (int n = 0; str[n] != '\0' && str[n] != '\n'; n++) {
            lenOfLine++;
        }
        if (field->width == 0) {
            field->width = lenOfLine;
        }
        if (lenOfLine > field->width) {
            printf("ERROR: \"LOAD\" loaded field have lines of different width!\n");
            fclose(fieldFile);
            return 0;
        }
        field->height++;

    }


    if (field->height > 100 || field->width > 100) {
        printf("ERROR: \"LOAD\" loaded field size bigger than 100x100!\n");
        fclose(fieldFile);
        return 0;
    }
    if (field->height < 10 || field->width < 10) {
        printf("ERROR: \"LOAD\" loaded field size less than 10x10!\n");
        fclose(fieldFile);
        return 0;
    }

 
    field->tiles = malloc(field->height * sizeof(char*));
    field->colors = malloc(field->height * sizeof(char*));
    for (int i = 0; i < field->height; i++) {
        field->tiles[i] = calloc(field->width + 1, sizeof(char));
        field->colors = calloc(field->width + 1, sizeof(char*));
    }

   
    rewind(fieldFile);
    for (int i = 0; i < field->height; i++) {
        if (fgets(str, sizeof(str), fieldFile) == NULL) {
            break;
        }
        for (int j = 0; str[j] != '\0' && str[j] != '\n'; j++) {
            char ch = str[j];

            if (strchr("_#@%^&abcdefghijklmnopqrstuvwxyz", ch) == NULL) {
                printf("ERROR: \"LOAD\" loaded field have unknown symbol: %c\n", ch);
                fclose(fieldFile);
                clear_field(field);
                return 0;
            }

            if (ch == '#') dinoOnField = 1;

            field->tiles[i][j] = ch;
            if (strchr("abcdefghijklmnopqrstuvwxyz", ch) != NULL) {
                field->colors[i][j] = ch;
            }
            else {
                field->colors[i][j] = '_';
            }
        }
    }

    if (!dinoOnField) {
        printf("ERROR: \"LOAD\" loaded field have no dino!\n");
        fclose(fieldFile);
        clear_field(field);
        return 0;
    }



    fclose(fieldFile);
    return 1;
}