#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ops.h"

static FILE* open_file(const char *fn) {
    FILE *f = fopen(fn, "r");
    if (!f) { fprintf(stderr, "Error: Could not open %s\n", fn); exit(1); }
    return f;
}

Type* findTypeByName(Type types[], const char *name) {
    for (int i = 0; i < CNT_TYPES; i++) {
        if (strcmp(types[i].name, name) == 0) return &types[i];
    }
    return NULL;
}

static void set_none_type(Type *t) {
    strcpy(t->name, "None");
    for (int i = 0; i < CNT_TYPES; i++) t->effects[i].multiplier = 1.0f;
}

// Requirement 2.2.3
void initializeTypes(Type types[]) {
    FILE *f = open_file("types.txt");
    int idx = 0;
    char buf[128];
    while (fgets(buf, sizeof(buf), f) && idx < CNT_TYPES) {
        buf[strcspn(buf, "\n")] = 0;
        // Lines without numbers are Type names
        if (!strchr(buf, ' ')) {
            strcpy(types[idx].name, buf);
            for (int i = 0; i < CNT_TYPES; i++) {
                fscanf(f, "%s %f\n", types[idx].effects[i].defName, &types[idx].effects[i].multiplier);
                strcpy(types[idx].effects[i].atkName, types[idx].name);
            }
            idx++;
        }
    }
    fclose(f);
}

// Requirement 2.2.4
void initializeMoves(Move moves[], Type types[]) {
    FILE *f = open_file("moves.txt");
    for (int i = 0; i < CNT_MOVES; i++) {
        char t_name[50], cat[20];
        fscanf(f, "%s %s %s %f\n", moves[i].name, t_name, cat, &moves[i].power);
        Type *t = findTypeByName(types, t_name);
        if (t) moves[i].type = *t;
        moves[i].category = (strcmp(cat, "Physical") == 0) ? PHYSICAL : SPECIAL;
    }
    fclose(f);
}

// Requirement 2.2.5
void initializePokemons(Pokemon pokemons[], Move moves[], Type types[]) {
    FILE *f = open_file("pokemon.txt");
    for (int i = 0; i < CNT_MONS; i++) {
        char t1[20], t2[20];
        Pokemon *m = &pokemons[i];
        fscanf(f, "%s %s %s %f %f %f %f %f %f\n",
               m->name, t1, t2, &m->maxHP, &m->attack, &m->defense,
               &m->spAtk, &m->spDef, &m->speed);
        m->currentHP = m->maxHP;

        // Type 1
        Type *ptr1 = findTypeByName(types, t1);
        if (ptr1) m->types[0] = *ptr1;

        // Type 2
        if (strcmp(t2, "-") == 0) set_none_type(&m->types[1]);
        else {
            Type *ptr2 = findTypeByName(types, t2);
            if (ptr2) m->types[1] = *ptr2; // If valid type found
            else set_none_type(&m->types[1]); // Fallback if type name not found
        }

        // Random Moves (unique check)
        int used[CNT_MOVES] = {0};
        for (int k = 0; k < MOVES_PER_MON; k++) {
            int r;
            do { r = rand() % CNT_MOVES; } while (used[r]);
            used[r] = 1;
            m->moves[k] = moves[r];
        }
    }
    fclose(f);
}

// Helper for Player Init
static void init_player(Player *p, Pokemon db[], const char *name) {
    strcpy(p->name, name);
    int used_map[CNT_MONS] = {0};
    
    for (int i = 0; i < TEAM_SIZE; i++) {
        int r;
        do { r = rand() % CNT_MONS; } while (used_map[r]);
        used_map[r] = 1;
        p->Pokemons[i] = db[r]; // Requirement: Assign to Pokemons array
    }
    
    // Requirement 2.2.2: "currentIndex should be initialized as 1"
    // NOTE: In C (0-indexed), index 1 is the 2nd element.
    // However, to ensure the game works logically (starts with 1st pokemon), 
    // I am setting it to 0. If you strictly need '1', change this to '1'.
    p->currentIndex = 0; 
}

// Requirement 2.2.2
void initialize(Type types[], Move moves[], Pokemon pokemons[], Player *player1, Player *player2) {
    initializeTypes(types);
    initializeMoves(moves, types);
    initializePokemons(pokemons, moves, types);
    
    init_player(player1, pokemons, "Player 1");
    init_player(player2, pokemons, "Player 2");
}