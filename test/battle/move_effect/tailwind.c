#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_TAILWIND) == EFFECT_TAILWIND);
}

SINGLE_BATTLE_TEST("Tailwind applies for 3 turns (Gen4) or 4 turns (Gen5+)")
{
    u32 config;
    PARAMETRIZE { config = GEN_4; }
    PARAMETRIZE { config = GEN_5; }
    GIVEN {
        WITH_CONFIG(B_TAILWIND_TURNS, config);
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(15); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_TAILWIND); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Qulbutoké ennemi utilise Célébration !");
        MESSAGE("Qulbutoké utilise Vent Arrière !");

        MESSAGE("Qulbutoké utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("Qulbutoké utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        if (config >= GEN_5) {
            MESSAGE("Qulbutoké utilise Célébration !");
            MESSAGE("Qulbutoké ennemi utilise Célébration !");
        }

        MESSAGE("Qulbutoké ennemi utilise Célébration !");
        MESSAGE("Qulbutoké utilise Célébration !");
    }
}

DOUBLE_BATTLE_TEST("Tailwind doesn't affect the partner on the same turn it's used (Gen4-7)")
{
    GIVEN {
        WITH_CONFIG(B_RECALC_TURN_AFTER_ACTIONS, GEN_7);
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        PLAYER(SPECIES_WYNAUT) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(15); }
        OPPONENT(SPECIES_WYNAUT) { Speed(14); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_TAILWIND); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Vent Arrière !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");
        MESSAGE("Okéoké ennemi utilise Célébration !");
        MESSAGE("Okéoké utilise Célébration !");
    }
}

DOUBLE_BATTLE_TEST("Tailwind affects the partner on the same turn it's used (Gen8+)")
{
    GIVEN {
        WITH_CONFIG(B_RECALC_TURN_AFTER_ACTIONS, GEN_8);
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        PLAYER(SPECIES_WYNAUT) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(15); }
        OPPONENT(SPECIES_WYNAUT) { Speed(14); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_TAILWIND); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Vent Arrière !");
        MESSAGE("Okéoké utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");
        MESSAGE("Okéoké ennemi utilise Célébration !");
    }
}
