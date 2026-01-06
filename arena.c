#include <stdio.h>
#include "ops.h"

// --- Existing helper functions (flush_in, has_alive_mons, inputs...) --- 
// (Keep the previous code for flush_in, has_alive_mons, get_main_choice, 
//  get_move_selection, get_switch_selection, update_if_fainted, game_round here)

static void flush_in() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int has_alive_mons(Player *p) {
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (p->Pokemons[i].currentHP > 0) return 1;
    }
    return 0;
}

static int get_main_choice(Player *p) {
    int sel = 0;
    while (1) {
        printf("%s >> [1] Attack | [2] Change Pokemon: ", p->name);
        if (scanf("%d", &sel) == 1 && (sel == 1 || sel == 2)) return sel;
        printf("Please input 1 or 2.\n");
        flush_in();
    }
}

static int get_move_selection(Player *p) {
    Pokemon *m = &p->Pokemons[p->currentIndex];
    printf("Moves for %s:\n", m->name);
    for (int i = 0; i < MOVES_PER_MON; i++) {
        printf("  %d. %s\n", i + 1, m->moves[i].name);
    }
    
    int sel = 0;
    while (1) {
        printf("Please select a move: ");
        if (scanf("%d", &sel) == 1 && sel >= 1 && sel <= 4) return sel - 1;
        flush_in();
    }
}

static int get_switch_selection(Player *p) {
    while (1) {
        printf("Available Pokemons for %s:\n", p->name);
        for (int i = 0; i < TEAM_SIZE; i++) {
            if (p->Pokemons[i].currentHP > 0) {
                printf("  %d. %s (HP: %.0f)\n", i + 1, p->Pokemons[i].name, p->Pokemons[i].currentHP);
            }
        }
        
        int sel = 0;
        printf("Please select a Pokemon to switch: ");
        if (scanf("%d", &sel) == 1) {
            int idx = sel - 1;
            if (idx >= 0 && idx < TEAM_SIZE && p->Pokemons[idx].currentHP > 0 && idx != p->currentIndex) {
                return idx;
            }
            if (idx == p->currentIndex) printf("That Pokemon is already active.\n");
            else printf("Invalid selection or Pokemon fainted.\n");
        } else {
            flush_in();
        }
    }
}

static void update_if_fainted(Player *p) {
    if (p->Pokemons[p->currentIndex].currentHP <= 0) {
        if (!has_alive_mons(p)) return; 
        
        printf("%s must switch pokemon!\n", p->name);
        
        for (int i = 0; i < TEAM_SIZE; i++) {
            if (p->Pokemons[i].currentHP > 0) {
                p->currentIndex = i;
                printf("%s sends out %s!\n", p->name, p->Pokemons[i].name);
                return;
            }
        }
    }
}

void game_round(Player *player1, Player *player2) {
    Pokemon *m1 = &player1->Pokemons[player1->currentIndex];
    Pokemon *m2 = &player2->Pokemons[player2->currentIndex];

    printf("\n--- ROUND START ---\n");
    printf("%s (%s): %.0f HP vs %s (%s): %.0f HP\n", 
           player1->name, m1->name, m1->currentHP,
           player2->name, m2->name, m2->currentHP);

    int c1 = get_main_choice(player1);
    int c2 = get_main_choice(player2);
    int m1_idx = -1;
    int m2_idx = -1;

    if (c1 == 1) {
        m1_idx = get_move_selection(player1);
    } else {
        int old = player1->currentIndex;
        player1->currentIndex = get_switch_selection(player1);
        printf("%s withdraws %s and sends out %s!\n", player1->name, player1->Pokemons[old].name, player1->Pokemons[player1->currentIndex].name);
    }

    if (c2 == 1) {
        m2_idx = get_move_selection(player2);
    } else {
        int old = player2->currentIndex;
        player2->currentIndex = get_switch_selection(player2);
        printf("%s withdraws %s and sends out %s!\n", player2->name, player2->Pokemons[old].name, player2->Pokemons[player2->currentIndex].name);
    }

    applyDamage(player1, player2, c1, m1_idx, c2, m2_idx);

    update_if_fainted(player1);
    update_if_fainted(player2);
}

void game(Player *player1, Player *player2) {
    while (has_alive_mons(player1) && has_alive_mons(player2)) {
        game_round(player1, player2);
    }
    
    printf("\n=== GAME OVER ===\n");
    if (has_alive_mons(player1)) printf("Winner: %s\n", player1->name);
    else printf("Winner: %s\n", player2->name);
}

// --- NEW FUNCTION ---
int ask_rematch() {
    int sel = 0;
    while (1) {
        printf("\nWould you like to play again?\n");
        printf("[1] Yes (New Teams)\n");
        printf("[0] No (Exit)\n");
        printf(">> ");
        
        if (scanf("%d", &sel) == 1) {
            if (sel == 1) return 1;
            if (sel == 0) return 0;
        }
        flush_in();
        printf("Invalid input.\n");
    }
}