#ifndef DEFS_H
#define DEFS_H

#define MAX_NAME_LEN 20
#define CNT_TYPES 18
#define CNT_MOVES 486
#define CNT_MONS 1015
#define MOVES_PER_MON 4
#define TEAM_SIZE 6

typedef enum {
    PHYSICAL,
    SPECIAL
} Category;

typedef struct {
    char atkName[MAX_NAME_LEN];
    char defName[MAX_NAME_LEN];
    float multiplier;
} TypeEffect;

typedef struct {
    char name[MAX_NAME_LEN];
    TypeEffect effects[CNT_TYPES];
} Type;

typedef struct {
    char name[MAX_NAME_LEN];
    Type type;
    Category category;
    float power;
} Move;

typedef struct {
    char name[MAX_NAME_LEN];
    Type types[2];
    float maxHP;
    float currentHP;
    float attack;
    float defense;
    float spAtk;
    float spDef;
    float speed;
    Move moves[MOVES_PER_MON];
} Pokemon;

typedef struct {
    char name[MAX_NAME_LEN];
    Pokemon Pokemons[TEAM_SIZE]; // Requirement: Capital 'P'
    int currentIndex;
} Player;

#endif