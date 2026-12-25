#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Delta Stream ends before Drizzle starts rain")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ENTRAINMENT; }
    PARAMETRIZE { move = MOVE_ROLE_PLAY; }
    PARAMETRIZE { move = MOVE_DOODLE; }

    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE, move); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PELIPPER) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
        }

        if (move == MOVE_ENTRAINMENT) {
            TURN { MOVE(opponentLeft, move, target: playerLeft); }
        } else {
            TURN { MOVE(playerLeft, move, target: opponentLeft); }
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, playerLeft);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STRONG_WINDS);
        if (move == MOVE_ENTRAINMENT) {
            ANIMATION(ANIM_TYPE_MOVE, move, opponentLeft);
        } else {
            ANIMATION(ANIM_TYPE_MOVE, move, playerLeft);
        }

        MESSAGE("Le vent mystérieux se dissipe !");
        ABILITY_POPUP(playerLeft, ABILITY_DRIZZLE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RAIN_CONTINUES);
        if (move == MOVE_DOODLE) {
            ABILITY_POPUP(playerRight);
        }

        // The second rain animation is the end-of-turn continuation.
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RAIN_CONTINUES);
    }
}

DOUBLE_BATTLE_TEST("Delta Stream persists when another holder sustains it during an Ability replacement")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ENTRAINMENT; }
    PARAMETRIZE { move = MOVE_ROLE_PLAY; }
    PARAMETRIZE { move = MOVE_DOODLE; }

    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE, move); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PELIPPER) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
            MOVE(opponentRight, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
        }

        if (move == MOVE_ENTRAINMENT) {
            TURN { MOVE(opponentLeft, move, target: playerLeft); }
        } else {
            TURN { MOVE(playerLeft, move, target: opponentLeft); }
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, playerLeft);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STRONG_WINDS);
        if (move == MOVE_ENTRAINMENT) {
            ANIMATION(ANIM_TYPE_MOVE, move, opponentLeft);
        } else {
            ANIMATION(ANIM_TYPE_MOVE, move, playerLeft);
        }

        NOT MESSAGE("Le vent mystérieux se dissipe !");
        ABILITY_POPUP(playerLeft, ABILITY_DRIZZLE);
        if (move == MOVE_DOODLE) {
            NOT MESSAGE("Le vent mystérieux se dissipe !");
            ABILITY_POPUP(playerRight, ABILITY_DRIZZLE);
        }

        NOT MESSAGE("Le vent mystérieux se dissipe !");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STRONG_WINDS);
        NOT MESSAGE("Le vent mystérieux se dissipe !");
    }
}

// Effects of strong winds are handled in test/battle/weather/strong_winds.c

//TO_DO_BATTLE_TEST("Delta Stream doesn't activate if is sent-out in a rotated-out position (Rotation)")
//TO_DO_BATTLE_TEST("Delta Stream doesn't activate if is rotated-in (Rotation)")
DOUBLE_BATTLE_TEST("Delta Stream doesn't activate if there's already strong winds")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
            MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
        }
    } SCENE {
        ABILITY_POPUP(opponentLeft, ABILITY_DELTA_STREAM);
        MESSAGE("Un vent mystérieux protège les Pokémon de type Vol !");
        NONE_OF {
            ABILITY_POPUP(playerLeft, ABILITY_DELTA_STREAM);
            MESSAGE("Un vent mystérieux protège les Pokémon de type Vol !");
        }
    }
}

DOUBLE_BATTLE_TEST("Strong winds continue as long as there's a Pokémon with Delta Stream on the field")
{
    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { HP(1); Speed(5); Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(4); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(3); }
        OPPONENT(SPECIES_RAYQUAZA) { Speed(2); Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE, MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
            MOVE(opponentLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
        }
        TURN { MOVE(opponentLeft, MOVE_SCRATCH, target: playerLeft); SEND_OUT(playerLeft, 2); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_DELTA_STREAM);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponentLeft);
        HP_BAR(playerLeft);
        NOT MESSAGE("Le vent mystérieux se dissipe !");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_STRONG_WINDS);
    }
}

SINGLE_BATTLE_TEST("Delta Stream fails if overworld weather is present (Gen9)")
{
    SetStartingStatus(STARTING_STATUS_WEATHER_SUN);

    GIVEN {
        PLAYER(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DELTA_STREAM);
        MESSAGE("Mais cela échoue !");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SUN);
        ResetStartingStatuses();
    }
}
