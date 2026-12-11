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
void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber);
void applyDamage(Player *player1, Player *player2,
                 int action1, int moveIndex1, int action2, int moveIndex2,
                 char *piece1, char *piece2);
void game(Player *player1, Player *player2);
void freeMemory(Move *moves, Pokemon *pokemons);
int hasAlive(const Player *player);

#define PIECE_SIZE 128
#define ATTACK 1
#define CHANGE 2
#define MOVE 3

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

    game(&Player1, &Player2);

    freeMemory(Moves, Pokemons);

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

int readNumber(void)
{
    int n;
    int result = scanf("%d", &n);

    if (result == EOF) {
        printf("Input ended.\n");
        exit(1);
    }

    if (result != 1) {
        int c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        return -1;
    }

    return n;
}

int hasSwitchOption(const Player *player)
{
    for (int i = 0; i < 6; i++) {
        if (i != player->currentIndex && player->Pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}

int chooseAction(const Player *player)
{
    while (1) {
        printf("%s, choose your action:\n", player->name);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("3 - Move\n");

        int choice = readNumber();

        if (choice == 2 && !hasSwitchOption(player)) {
            printf("No other Pokemon available to switch to.\n");
        } else if (choice >= 1 && choice <= 3) {
            return choice;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

int chooseMove(const Player *player)
{
    const Pokemon *pokemon = &player->Pokemons[player->currentIndex];

    for (int i = 0; i < 4; i++) {
        printf("%d - %s (range %d)", i + 1, pokemon->moves[i].name,
               pokemon->moves[i].range);
        if (i % 2 == 0) {
            printf("    ");
        } else {
            printf("\n");
        }
    }

    while (1) {
        printf("Please select a move: ");
        int choice = readNumber();

        if (choice >= 1 && choice <= 4) {
            return choice - 1;
        }
        printf("Invalid choice.\n");
    }
}

int choosePokemon(const Player *player)
{
    for (int i = 0; i < 6; i++) {
        if (i != player->currentIndex && player->Pokemons[i].currentHP > 0) {
            printf("%d - %s\n", i + 1, player->Pokemons[i].name);
        }
    }

    while (1) {
        printf("Please select a Pokemon to switch: ");
        int choice = readNumber();

        if (choice >= 1 && choice <= 6 && choice - 1 != player->currentIndex
            && player->Pokemons[choice - 1].currentHP > 0) {
            return choice - 1;
        }
        printf("Invalid choice.\n");
    }
}

Position chooseTarget(const Player *player, const Player *opponent)
{
    Position target;

    while (1) {
        printf("Please enter target x and y: ");

        int result = scanf("%d %d", &target.x, &target.y);
        if (result == EOF) {
            printf("Input ended.\n");
            exit(1);
        }
        if (result != 2) {
            int c = getchar();
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
            printf("Invalid target.\n");
            continue;
        }

        int inside = target.x >= 0 && target.x <= 9
                     && target.y >= 0 && target.y <= 9;
        if (!inside) {
            printf("Invalid target: outside the board.\n");
            continue;
        }

        if (target.x == opponent->position.x
            && target.y == opponent->position.y) {
            printf("Invalid target: the opponent is there.\n");
            continue;
        }

        int distance = calculateDistance(player->position, target);
        if (distance < 1 || distance > 3) {
            printf("Invalid target: you can move 1 to 3 cells.\n");
            continue;
        }

        return target;
    }
}

void movePlayer(Player *mover, const Player *other, Position target,
                char *piece)
{
    const char *name = mover->Pokemons[mover->currentIndex].name;

    if (target.x == other->position.x && target.y == other->position.y) {
        snprintf(piece, PIECE_SIZE, "%s could not move to (%d,%d)", name,
                 target.x, target.y);
    } else {
        mover->position = target;
        snprintf(piece, PIECE_SIZE, "%s moved to (%d,%d)", name, target.x, target.y);
    }
}

float getMultiplier(const Type *attackType, const Type *defenderType)
{
    for (int i = 0; i < 19; i++) {
        if (strcmp(attackType->effects[i].defName, defenderType->name) == 0) {
            return attackType->effects[i].multiplier;
        }
    }
    return 1;
}

void attackOnce(Player *attacker, Player *defender, int moveIndex,
                char *piece)
{
    Pokemon *a = &attacker->Pokemons[attacker->currentIndex];
    Pokemon *d = &defender->Pokemons[defender->currentIndex];
    Move *move = &a->moves[moveIndex];

    int distance = calculateDistance(attacker->position, defender->position);
    if (distance > move->range) {
        printf("%s is out of range! (distance %d, range %d)\n",
               move->name, distance, move->range);
        snprintf(piece, PIECE_SIZE, "%s used %s but it was out of range",
                 a->name, move->name);
        return;
    }

    float atk;
    float def;
    if (move->category == PHYSICAL) {
        atk = a->attack;
        def = d->defense;
    } else {
        atk = a->spAtk;
        def = d->spDef;
    }

    float effect1 = getMultiplier(&move->type, &d->types[0]);
    float effect2 = getMultiplier(&move->type, &d->types[1]);

    float stab = 1;
    if (strcmp(move->type.name, a->types[0].name) == 0
        || strcmp(move->type.name, a->types[1].name) == 0) {
        stab = 1.5;
    }

    int damage = (int)(move->power * (atk / def) * effect1 * effect2 * stab);

    d->currentHP = d->currentHP - damage;
    if (d->currentHP < 0) {
        d->currentHP = 0;
    }

    if (d->currentHP == 0) {
        snprintf(piece, PIECE_SIZE, "%s used %s (%d damage), %s fainted",
                 a->name, move->name, damage, d->name);
    } else {
        snprintf(piece, PIECE_SIZE, "%s used %s (%d damage)",
                 a->name, move->name, damage);
    }
}

void applyDamage(Player *player1, Player *player2,
                 int action1, int moveIndex1, int action2, int moveIndex2,
                 char *piece1, char *piece2)
{
    Pokemon *a1 = &player1->Pokemons[player1->currentIndex];
    Pokemon *a2 = &player2->Pokemons[player2->currentIndex];

    if (a1->speed >= a2->speed) {
        if (action1 == ATTACK) {
            attackOnce(player1, player2, moveIndex1, piece1);
        }
        if (action2 == ATTACK) {
            if (a2->currentHP > 0) {
                attackOnce(player2, player1, moveIndex2, piece2);
            } else {
                snprintf(piece2, PIECE_SIZE, "%s fainted and could not attack",
                         a2->name);
            }
        }
    } else {
        if (action2 == ATTACK) {
            attackOnce(player2, player1, moveIndex2, piece2);
        }
        if (action1 == ATTACK) {
            if (a1->currentHP > 0) {
                attackOnce(player1, player2, moveIndex1, piece1);
            } else {
                snprintf(piece1, PIECE_SIZE, "%s fainted and could not attack",
                         a1->name);
            }
        }
    }
}

int replaceFainted(Player *player)
{
    for (int k = 1; k <= 6; k++) {
        int index = (player->currentIndex + k) % 6;
        if (player->Pokemons[index].currentHP > 0) {
            player->currentIndex = index;
            return 1;
        }
    }
    return 0;
}

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber)
{
    printBoard(player1, player2);

    int action1 = chooseAction(player1);
    int action2 = chooseAction(player2);

    int moveIndex1 = 0;
    int moveIndex2 = 0;
    int newIndex1 = 0;
    int newIndex2 = 0;
    Position target1 = player1->position;
    Position target2 = player2->position;

    if (action1 == ATTACK) {
        moveIndex1 = chooseMove(player1);
    } else if (action1 == CHANGE) {
        newIndex1 = choosePokemon(player1);
    } else {
        target1 = chooseTarget(player1, player2);
    }

    if (action2 == ATTACK) {
        moveIndex2 = chooseMove(player2);
    } else if (action2 == CHANGE) {
        newIndex2 = choosePokemon(player2);
    } else {
        target2 = chooseTarget(player2, player1);
    }

    char piece1[PIECE_SIZE] = "";
    char piece2[PIECE_SIZE] = "";

    if (action1 == CHANGE) {
        snprintf(piece1, PIECE_SIZE, "%s switched to %s",
                 player1->Pokemons[player1->currentIndex].name,
                 player1->Pokemons[newIndex1].name);
        player1->currentIndex = newIndex1;
    }
    if (action2 == CHANGE) {
        snprintf(piece2, PIECE_SIZE, "%s switched to %s",
                 player2->Pokemons[player2->currentIndex].name,
                 player2->Pokemons[newIndex2].name);
        player2->currentIndex = newIndex2;
    }

    int speed1 = player1->Pokemons[player1->currentIndex].speed;
    int speed2 = player2->Pokemons[player2->currentIndex].speed;

    if (speed1 >= speed2) {
        if (action1 == MOVE) {
            movePlayer(player1, player2, target1, piece1);
        }
        if (action2 == MOVE) {
            movePlayer(player2, player1, target2, piece2);
        }
    } else {
        if (action2 == MOVE) {
            movePlayer(player2, player1, target2, piece2);
        }
        if (action1 == MOVE) {
            movePlayer(player1, player2, target1, piece1);
        }
    }

    applyDamage(player1, player2, action1, moveIndex1, action2, moveIndex2,
                piece1, piece2);

    if (player1->Pokemons[player1->currentIndex].currentHP <= 0) {
        replaceFainted(player1);
    }
    if (player2->Pokemons[player2->currentIndex].currentHP <= 0) {
        replaceFainted(player2);
    }

    printf("%s\n%s\n", piece1, piece2);

    log->roundNumber = roundNumber;
    snprintf(log->summary, 200, "%.98s - %.98s", piece1, piece2);
}

int hasAlive(const Player *player)
{
    for (int i = 0; i < 6; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}

void game(Player *player1, Player *player2)
{
    RoundLog *history = NULL;
    int roundNumber = 0;

    while (hasAlive(player1) && hasAlive(player2)) {
        roundNumber++;

        RoundLog *bigger = realloc(history, roundNumber * sizeof(RoundLog));
        if (bigger == NULL) {
            printf("Error: memory allocation failed for battle history\n");
            free(history);
            exit(1);
        }
        history = bigger;

        playRound(player1, player2, &history[roundNumber - 1], roundNumber);
    }

    if (hasAlive(player1)) {
        printf("\n%s wins the game!\n", player1->name);
    } else {
        printf("\n%s wins the game!\n", player2->name);
    }

    printf("\nBattle history:\n");
    for (int i = 0; i < roundNumber; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }

    free(history);
}

void freeMemory(Move *moves, Pokemon *pokemons)
{
    free(moves);
    free(pokemons);
}
