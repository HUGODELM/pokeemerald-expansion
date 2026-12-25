#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Teraform Zero clears weather and terrain upon activation")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_TAPU_KOKO) { Ability(ABILITY_ELECTRIC_SURGE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_TERAFORM_ZERO);
        MESSAGE("La pluie s'arrête.");
        MESSAGE("L'électricité disparaît du terrain.");
    }
}

DOUBLE_BATTLE_TEST("Teraform Zero can be supressed")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); }
        OPPONENT(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_TAPU_KOKO) { Ability(ABILITY_ELECTRIC_SURGE); }
    } WHEN {
        TURN { SWITCH(playerRight, 2); MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
    } SCENE {
        ABILITY_POPUP(playerRight, ABILITY_NEUTRALIZING_GAS);
        NONE_OF {
            MESSAGE("La pluie s'arrête.");
            MESSAGE("L'électricité disparaît du terrain.");
        }
    }
}

SINGLE_BATTLE_TEST("Teraform Zero can be replaced")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_WORRY_SEED) == EFFECT_OVERWRITE_ABILITY);
        ASSUME(GetMoveEffect(MOVE_REST) == EFFECT_REST);
        PLAYER(SPECIES_TERAPAGOS);
        OPPONENT(SPECIES_WHIMSICOTT) { Ability(ABILITY_PRANKSTER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(opponent, MOVE_WORRY_SEED); MOVE(player, MOVE_REST, gimmick: GIMMICK_TERA); }
    } SCENE {
        MESSAGE("Farfaduvet ennemi utilise Soucigraine !");
        MESSAGE("Terapagos obtient le talent Insomnia !");
        MESSAGE("Terapagos utilise Repos !");
        ABILITY_POPUP(player, ABILITY_INSOMNIA);
        MESSAGE("Terapagos reste éveillé !");
    }
}

SINGLE_BATTLE_TEST("Teraform Zero cannot be swapped")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SKILL_SWAP) == EFFECT_SKILL_SWAP);
        PLAYER(SPECIES_TERAPAGOS);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); MOVE(opponent, MOVE_SKILL_SWAP); }
    } SCENE {
        MESSAGE("Qulbutoké ennemi utilise Échange !");
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Teraform Zero cannot be copied")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_ROLE_PLAY) == EFFECT_ROLE_PLAY);
        PLAYER(SPECIES_TERAPAGOS);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); MOVE(opponent, MOVE_ROLE_PLAY); }
    } SCENE {
        MESSAGE("Qulbutoké ennemi utilise Imitation !");
        MESSAGE("Mais cela échoue !");
    }
}

DOUBLE_BATTLE_TEST("Teraform Zero shouldn't cause Neutralizing Gas to show it's popup when trying to activate")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        PLAYER(SPECIES_ABSOL) { Ability(ABILITY_PRESSURE); }
        PLAYER(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); }
        OPPONENT(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_TAPU_KOKO) { Ability(ABILITY_ELECTRIC_SURGE); }
    } WHEN {
        TURN {  SWITCH(playerRight, 2); MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
    } SCENE {
        MESSAGE("Terapagos accumule de l'énergie !");
        MESSAGE("Terapagos téracristallise et devient de type Stellaire !");
        NOT ABILITY_POPUP(playerRight, ABILITY_NEUTRALIZING_GAS);
        MESSAGE("Terapagos utilise Célébration !");
    }
}

SINGLE_BATTLE_TEST("Teraform Zero doesn't activate if there is no weather or terrain")
{
    GIVEN {
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_CHARGE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_ACTIVATE, player);
        NOT ABILITY_POPUP(player, ABILITY_TERAFORM_ZERO);
    }
}

SINGLE_BATTLE_TEST("Teraform Zero doesn't reactivate when Terapagos-Stellar switches back in")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_RAIN_DANCE) == EFFECT_WEATHER);
        ASSUME(GetMoveWeatherType(MOVE_RAIN_DANCE) == BATTLE_WEATHER_RAIN);
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KYOGRE) { Ability(ABILITY_DRIZZLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_RAIN_DANCE); }
        TURN { SWITCH(player, 0); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_CHARGE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_ACTIVATE, player);
        ABILITY_POPUP(player, ABILITY_TERAFORM_ZERO);
        MESSAGE("La pluie s'arrête.");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_DANCE, opponent);
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_TERAFORM_ZERO);
            MESSAGE("La pluie s'arrête.");
        }
    }
}

SINGLE_BATTLE_TEST("Teraform Zero fails if overworld weather is present (Gen9)")
{
    SetStartingStatus(STARTING_STATUS_WEATHER_SUN);

    GIVEN {
        WITH_CONFIG(B_OVERWORLD_WEATHER_OVERRIDE, GEN_9);
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        OPPONENT(SPECIES_LANDORUS);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TERAFORM_ZERO);
        MESSAGE("Mais cela échoue !");
    } THEN {
        ResetStartingStatuses();
    }
}

SINGLE_BATTLE_TEST("Teraform Zero removes terrain but not overworld weather (Gen9)")
{
    SetStartingStatus(STARTING_STATUS_WEATHER_SUN);

    GIVEN {
        WITH_CONFIG(B_OVERWORLD_WEATHER_OVERRIDE, GEN_9);
        PLAYER(SPECIES_TERAPAGOS_TERASTAL);
        OPPONENT(SPECIES_RILLABOOM) { Ability(ABILITY_GRASSY_SURGE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); }
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TERAFORM_ZERO);
        MESSAGE("L'herbe disparaît du terrain.");
    } THEN {
        ResetStartingStatuses();
    }
}
