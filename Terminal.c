#include "Terminal.h"

void visualize(struct Field* field, int interval) {
    print_field(field);
#ifdef _WIN64
    Sleep(interval * 1000);
#else
    sleep(interval);
#endif


#ifdef _WIN64
    system("cls");
#else
    system("clear");
#endif
}

void handle_options(char* args[], int* inter, int* visOn, int* saveOn) {
    for (int n = 3; args[n] != NULL; n++) {
        if (strcmp(args[n], "interval") == 0) {
            if (args[n + 1] == NULL) {
                printf("Interval option needs argument after it!\n");
                return;
            }

            char* endptr;
            int resinter = (int)strtol(args[n + 1], &endptr, 10);

            if (*endptr != '\0') {
                printf("Invalid interval value: '%s'. Must be a number. Value set to default\n", args[n + 1]);
                return;
            }

          
            if (resinter <= 0) {
                printf("Interval must be a positive number. Got: %ld. Value set to default\n", resinter);
                return;
            }

            
            *inter = resinter;
            n++;
            continue;
        }
        if (strcmp(args[n], "no-display") == 0) {
            *visOn = 0;
            continue;
        }
        if (strcmp(args[n], "no-save") == 0) {
            *saveOn = 0;
            continue;
        }
        printf("Arg number %d: Unknown console option!\n", n);
    }
}

int field_save(struct Field* field, FILE* output) {
    for (int i = 0; i < field->height; i++) {
        for (int j = 0; j < field->width; j++) {
            fputc(field->tiles[i][j], output);
        }
        fputc('\n', output);  
    }
    return 1;
}

