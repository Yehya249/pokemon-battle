#ifndef STRUCTS_H
#define STRUCTS_H

/* Damage category of a move */
typedef enum {
    PHYSICAL,
    SPECIAL
} Category;

/* One entry of the type chart: attacker type vs defender type */
typedef struct {
    char atkName[20];
    char defName[20];
    float multiplier;
} TypeEffect;

/* A type with its effects against all 18 types + "None" = 19 */
typedef struct {
    char name[20];
    TypeEffect effects[19];
} Type;

typedef struct {
    char name[30];
    Type type;
    Category category;
    float power;
    int range;          /* set from category: physical 2, special 4 */
} Move;

typedef struct {
    int x;              /* column, 0-9 */
    int y;              /* row, 0-9 */
} Position;

typedef struct {
    char name[30];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[30];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct {
    int roundNumber;
    char summary[200];
} RoundLog;

#endif
