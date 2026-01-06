#ifndef OPS_H
#define OPS_H

#include "defs.h"

// Initialization
void initialize(Type types[], Move moves[], Pokemon pokemons[], Player *player1, Player *player2);
void initializeTypes(Type types[]);
void initializeMoves(Move moves[], Type types[]);
void initializePokemons(Pokemon pokemons[], Move moves[], Type types[]);

// Game Flow
void game(Player *player1, Player *player2);
void game_round(Player *player1, Player *player2);

// New Function
int ask_rematch(); 

// Mechanics
void applyDamage(Player *player1, Player *player2, int p1Choice, int p1MoveIndex, int p2Choice, int p2MoveIndex);
Type* findTypeByName(Type types[], const char *name);

#endif