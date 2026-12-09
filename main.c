#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"

void initializeTypes(Type types[]);
void makeNoneType(Type *none);

int main(void)
{
    Type types[18];

    initializeTypes(types);

    return 0;
}

void initializeTypes(Type types[])
{
    FILE *file = fopen("types.txt", "r");
    if (file == NULL) {
        printf("Error: could not open types.txt\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++) {
        fscanf(file, "%19s", types[i].name);

        for (int j = 0; j < 18; j++) {
            fscanf(file, "%19s %f",
                   types[i].effects[j].defName,
                   &types[i].effects[j].multiplier);
            strcpy(types[i].effects[j].atkName, types[i].name);
        }

        strcpy(types[i].effects[18].atkName, types[i].name);
        strcpy(types[i].effects[18].defName, "None");
        types[i].effects[18].multiplier = 1;
    }

    fclose(file);
}

void makeNoneType(Type *none)
{
    strcpy(none->name, "None");

    for (int j = 0; j < 19; j++) {
        strcpy(none->effects[j].atkName, "None");
        strcpy(none->effects[j].defName, "None");
        none->effects[j].multiplier = 1;
    }
}
