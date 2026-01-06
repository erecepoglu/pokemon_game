#include <stdio.h>
#include <string.h>
#include "ops.h"

// Requirement 2.1.1 & 2.2.8: Get multiplier from TypeEffect
static float get_eff(Type atk_type, Type def_type) {
    if (strcmp(def_type.name, "None") == 0) return 1.0f;
    for (int i = 0; i < CNT_TYPES; i++) {
        if (strcmp(atk_type.effects[i].defName, def_type.name) == 0)
            return atk_type.effects[i].multiplier;
    }
    return 1.0f;
}

// Requirement 2.2.8: Damage Formula
static float calc_single_damage(Pokemon *atk, Pokemon *def, Move *mv) {
    float a = (mv->category == PHYSICAL) ? atk->attack : atk->spAtk;
    float d = (mv->category == PHYSICAL) ? def->defense : def->spDef;

    float typeEffect1 = get_eff(mv->type, def->types[0]);
    float typeEffect2 = get_eff(mv->type, def->types[1]);
    
    float stab = 1.0f;
    if (strcmp(mv->type.name, atk->types[0].name) == 0 || 
        strcmp(mv->type.name, atk->types[1].name) == 0) {
        stab = 1.5f;
    }

    return mv->power * (a / d) * typeEffect1 * typeEffect2 * stab;
}

static int execute_move(Player *att, Player *def, int move_idx) {
    Pokemon *p_atk = &att->Pokemons[att->currentIndex];
    Pokemon *p_def = &def->Pokemons[def->currentIndex];

    // Cannot attack if fainted
    if (p_atk->currentHP <= 0) return 0;

    Move *m = &p_atk->moves[move_idx];
    float dmg = calc_single_damage(p_atk, p_def, m);
    
    p_def->currentHP -= dmg;
    
    printf("%s's %s uses %s! (%.1f dmg)\n", att->name, p_atk->name, m->name, dmg);

    if (p_def->currentHP <= 0) {
        p_def->currentHP = 0;
        printf("%s's %s fainted!\n", def->name, p_def->name);
        return 1; // Fainted
    }
    return 0; // Survived
}

// Requirement 2.2.8
void applyDamage(Player *player1, Player *player2, int p1Choice, int p1MoveIndex, int p2Choice, int p2MoveIndex) {
    // If a player chose 'Change Pokemon' (choice 2), they do not attack.
    // Logic: 
    // 1. Switches happen. (Handled in game_round before this, or logically "instant")
    // 2. Faster pokemon attacks.
    // 3. If defender survives, they attack back (unless they switched).

    Pokemon *mon1 = &player1->Pokemons[player1->currentIndex];
    Pokemon *mon2 = &player2->Pokemons[player2->currentIndex];

    int p1_faster = (mon1->speed >= mon2->speed);

    Player *first = p1_faster ? player1 : player2;
    Player *second = p1_faster ? player2 : player1;
    
    int act1 = p1_faster ? p1Choice : p2Choice;
    int act2 = p1_faster ? p2Choice : p1Choice;
    int idx1 = p1_faster ? p1MoveIndex : p2MoveIndex;
    int idx2 = p1_faster ? p2MoveIndex : p1MoveIndex;

    int second_fainted = 0;

    // First Pokemon Action
    if (act1 == 1) { // 1 = Attack
        second_fainted = execute_move(first, second, idx1);
    }

    // Second Pokemon Action (if not fainted and chose to Attack)
    if (act2 == 1 && !second_fainted) {
        execute_move(second, first, idx2);
    }
}