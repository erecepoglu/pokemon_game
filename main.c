#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ops.h"

int main(void) {
    // Seed random only once
    srand((unsigned int)time(NULL));

    Type Types[CNT_TYPES];
    Move Moves[CNT_MOVES];
    Pokemon Pokemons[CNT_MONS];
    Player Player1, Player2;

    do {
        printf("\nInitializing new game...\n");
        
        // Re-initialize resets HP, picks new random teams, and resets indexes
        initialize(Types, Moves, Pokemons, &Player1, &Player2);

        game(&Player1, &Player2);

    } while (ask_rematch());

    printf("Thanks for playing!\n");
    return 0;
}