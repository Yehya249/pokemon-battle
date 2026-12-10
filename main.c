#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"

void initializeTypes(Type types[]);
void makeNoneType(Type *none);
void initializeMoves(Move **moves, int *moveCount, Type types[]);
Type findType(Type types[], const char *name);
void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Move moves[], int moveCount, Type types[]);
void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2);
void assignTeam(Player *player, Pokemon pokemons[], int pokemonCount);
int calculateDistance(Position a, Position b);
void printBoard(const Player *player1, const Player *player2);

int main(void)
{
    Type types[18];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    Player Player1;
    Player Player2;

    initialize(types, &Moves, &moveCount, &Pokemons, &pokemonCount,
               &Player1, &Player2);

    printBoard(&Player1, &Player2);

    free(Pokemons);
    free(Moves);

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

Type findType(Type types[], const char *name)
{
    for (int i = 0; i < 18; i++) {
        if (strcmp(types[i].name, name) == 0) {
            return types[i];
        }
    }

    printf("Error: unknown type %s\n", name);
    exit(1);
}

void initializeMoves(Move **moves, int *moveCount, Type types[])
{
    FILE *file = fopen("moves.txt", "r");
    if (file == NULL) {
        printf("Error: could not open moves.txt\n");
        exit(1);
    }

    char line[200];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] != '\n') {
            count++;
        }
    }
    *moveCount = count;

    *moves = malloc(count * sizeof(Move));
    if (*moves == NULL) {
        printf("Error: memory allocation failed for moves\n");
        exit(1);
    }

    rewind(file);

    for (int i = 0; i < count; i++) {
        char typeName[20];
        char categoryName[20];

        fscanf(file, "%29s %19s %19s %f",
               (*moves)[i].name,
               typeName,
               categoryName,
               &(*moves)[i].power);

        (*moves)[i].type = findType(types, typeName);

        if (strcmp(categoryName, "Physical") == 0) {
            (*moves)[i].category = PHYSICAL;
            (*moves)[i].range = 2;
        } else {
            (*moves)[i].category = SPECIAL;
            (*moves)[i].range = 4;
        }
    }

    fclose(file);
}

void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Move moves[], int moveCount, Type types[])
{
    FILE *file = fopen("pokemon.txt", "r");
    if (file == NULL) {
        printf("Error: could not open pokemon.txt\n");
        exit(1);
    }

    char line[200];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] != '\n') {
            count++;
        }
    }
    *pokemonCount = count;

    *pokemons = malloc(count * sizeof(Pokemon));
    if (*pokemons == NULL) {
        printf("Error: memory allocation failed for pokemons\n");
        exit(1);
    }

    rewind(file);

    for (int i = 0; i < count; i++) {
        char type1Name[20];
        char type2Name[20];

        fscanf(file, "%29s %19s %19s %d %d %d %d %d %d",
               (*pokemons)[i].name,
               type1Name,
               type2Name,
               &(*pokemons)[i].maxHP,
               &(*pokemons)[i].attack,
               &(*pokemons)[i].defense,
               &(*pokemons)[i].spAtk,
               &(*pokemons)[i].spDef,
               &(*pokemons)[i].speed);

        (*pokemons)[i].currentHP = (*pokemons)[i].maxHP;

        (*pokemons)[i].types[0] = findType(types, type1Name);
        if (strcmp(type2Name, "-") == 0) {
            makeNoneType(&(*pokemons)[i].types[1]);
        } else {
            (*pokemons)[i].types[1] = findType(types, type2Name);
        }

        int chosen[4];
        int filled = 0;
        while (filled < 4) {
            int r = rand() % moveCount;

            int duplicate = 0;
            for (int j = 0; j < filled; j++) {
                if (chosen[j] == r) {
                    duplicate = 1;
                }
            }

            if (!duplicate) {
                chosen[filled] = r;
                (*pokemons)[i].moves[filled] = moves[r];
                filled++;
            }
        }
    }

    fclose(file);
}

void initialize(Type types[], Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2)
{
    initializeTypes(types);
    initializeMoves(moves, moveCount, types);
    initializePokemons(pokemons, pokemonCount, *moves, *moveCount, types);

    strcpy(player1->name, "Player 1");
    strcpy(player2->name, "Player 2");

    assignTeam(player1, *pokemons, *pokemonCount);
    assignTeam(player2, *pokemons, *pokemonCount);

    player1->currentIndex = 0;
    player2->currentIndex = 0;

    player1->position.x = 0;
    player1->position.y = 4;
    player2->position.x = 9;
    player2->position.y = 4;
}

void assignTeam(Player *player, Pokemon pokemons[], int pokemonCount)
{
    int chosen[6];
    int filled = 0;

    while (filled < 6) {
        int r = rand() % pokemonCount;

        int duplicate = 0;
        for (int j = 0; j < filled; j++) {
            if (chosen[j] == r) {
                duplicate = 1;
            }
        }

        if (!duplicate) {
            chosen[filled] = r;
            player->Pokemons[filled] = pokemons[r];
            filled++;
        }
    }
}

int calculateDistance(Position a, Position b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;

    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }

    return dx + dy;
}

void printBoard(const Player *player1, const Player *player2)
{
    char board[10][10];

    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            board[y][x] = '.';
        }
    }

    board[player1->position.y][player1->position.x] = '1';
    board[player2->position.y][player2->position.x] = '2';

    printf("  ");
    for (int x = 0; x < 10; x++) {
        printf("%d ", x);
    }
    printf("\n");

    for (int y = 0; y < 10; y++) {
        printf("%d ", y);
        for (int x = 0; x < 10; x++) {
            printf("%c ", board[y][x]);
        }
        printf("\n");
    }

    const Pokemon *p1 = &player1->Pokemons[player1->currentIndex];
    const Pokemon *p2 = &player2->Pokemons[player2->currentIndex];

    printf("1: %s HP %d/%d (%d,%d)\n", p1->name, p1->currentHP, p1->maxHP,
           player1->position.x, player1->position.y);
    printf("2: %s HP %d/%d (%d,%d)\n", p2->name, p2->currentHP, p2->maxHP,
           player2->position.x, player2->position.y);
    printf("Distance: %d\n", calculateDistance(player1->position,
                                               player2->position));
}
