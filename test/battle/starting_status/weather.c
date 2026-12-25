#include "global.h"
#include "event_data.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("SetStartingStatus starts a chosen weather at the beginning of battle and lasts infinitely long if it's defined as such")
{
    u16 weather;

    PARAMETRIZE { weather = STARTING_STATUS_WEATHER_SUN; }
    PARAMETRIZE { weather = STARTING_STATUS_WEATHER_RAIN; }
    PARAMETRIZE { weather = STARTING_STATUS_WEATHER_SANDSTORM; }
    PARAMETRIZE { weather = STARTING_STATUS_WEATHER_HAIL; }
    PARAMETRIZE { weather = STARTING_STATUS_WEATHER_SNOW_TEMPORARY; }

    SetStartingStatus(weather);

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        // More than 5 turns
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        switch (weather)
        {
        case STARTING_STATUS_WEATHER_SUN:
            MESSAGE("Le soleil brille !");
            break;
        case STARTING_STATUS_WEATHER_RAIN:
            MESSAGE("Il commence à pleuvoir !");
            break;
        case STARTING_STATUS_WEATHER_SANDSTORM:
            MESSAGE("Une tempête de sable se prépare !");
            break;
        case STARTING_STATUS_WEATHER_HAIL:
            MESSAGE("Il commence à grêler !");
            break;
        case STARTING_STATUS_WEATHER_SNOW_TEMPORARY:
            MESSAGE("Il commence à neiger !");
            break;
        }
        if (weather != STARTING_STATUS_WEATHER_SNOW_TEMPORARY) {
            NONE_OF {
                MESSAGE("Le soleil est redevenu normal.");
                MESSAGE("La pluie s'arrête.");
                MESSAGE("La tempête de sable se calme.");
                MESSAGE("La grêle s'arrête.");
            }
        } else {
            MESSAGE("La neige s'arrête.");
        }
    } THEN {
        ResetStartingStatuses();
    }
}

SINGLE_BATTLE_TEST("Weather started after the one which started the battle lasts only 5 turns")
{
    bool32 viaMove;

    PARAMETRIZE { viaMove = TRUE; }
    PARAMETRIZE { viaMove = FALSE; }

    SetStartingStatus(STARTING_STATUS_WEATHER_SUN);

    GIVEN {
        WITH_CONFIG(B_OVERWORLD_WEATHER_OVERRIDE, GEN_8);
        PLAYER(SPECIES_POLITOED) { Ability(viaMove == TRUE ? ABILITY_DAMP : ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        // More than 5 turns
        TURN { MOVE(player, viaMove == TRUE ? MOVE_RAIN_DANCE : MOVE_CELEBRATE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        // Harsh Sunlight at battle's start
        MESSAGE("Le soleil brille !");
        // Player uses Rain Dance
        if (viaMove) {
            MESSAGE("Tarpaud utilise Danse Pluie !");
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_DANCE, player);
            MESSAGE("Il commence à pleuvoir !");
        } else {
            ABILITY_POPUP(player, ABILITY_DRIZZLE);
            MESSAGE("Il commence à pleuvoir !");
        }

        // 5 turns
        MESSAGE("Tarpaud utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("Tarpaud utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("Tarpaud utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("La pluie s'arrête.");
    } THEN {
        ResetStartingStatuses();
    }
}

// In game: Overworld rain cures status AFTER end of turn 1 (Test result is accurate)
SINGLE_BATTLE_TEST("StartingStatus weather activates weather-reliant abilities")
{
    SetStartingStatus(STARTING_STATUS_WEATHER_RAIN);

    GIVEN {
        PLAYER(SPECIES_SWANNA) { Ability(ABILITY_HYDRATION); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("Il commence à pleuvoir !");
        ABILITY_POPUP(player, ABILITY_HYDRATION);
        MESSAGE("Lakmécygne n'est plus brûlé !");
        STATUS_ICON(player, none: TRUE);
    } THEN {
        ResetStartingStatuses();
    }
}

SINGLE_BATTLE_TEST("Overworld weather cannot be overridden (Gen9)")
{
    bool32 viaMove;

    PARAMETRIZE { viaMove = TRUE; }
    PARAMETRIZE { viaMove = FALSE; }

    SetStartingStatus(STARTING_STATUS_WEATHER_SUN);

    GIVEN {
        WITH_CONFIG(B_OVERWORLD_WEATHER_OVERRIDE, GEN_9);
        PLAYER(SPECIES_POLITOED) { Ability(viaMove == TRUE ? ABILITY_DAMP : ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, viaMove == TRUE ? MOVE_RAIN_DANCE : MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Le soleil brille !");
        if (viaMove) {
            MESSAGE("Tarpaud utilise Danse Pluie !");
            NONE_OF {
                ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_DANCE, player);
                MESSAGE("Il commence à pleuvoir !");
            }
        } else {
            ABILITY_POPUP(player, ABILITY_DRIZZLE);
            NOT MESSAGE("Il commence à pleuvoir !");
        }
    } THEN {
        ResetStartingStatuses();
    }
}
