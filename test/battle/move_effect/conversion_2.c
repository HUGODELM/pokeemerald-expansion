#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Conversion 2's type change considers Inverse Battles")
{
    u32 config;
    PARAMETRIZE { config = GEN_4; }
    PARAMETRIZE { config = GEN_5; }

    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, config);
        FLAG_SET(B_FLAG_INVERSE_BATTLE);
        ASSUME(GetMoveType(MOVE_OMINOUS_WIND) == TYPE_GHOST);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_OMINOUS_WIND); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        MESSAGE("Qulbutoké prend le type Spectre !");
    }
}

SINGLE_BATTLE_TEST("Conversion 2 randomly changes the type of the user to a type that resists the last move that hit the user (Gen 1-4)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_4);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMINOUS_WIND); MOVE(opponent, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké utilise Vent Mauvais !");
        // turn 1
        ONE_OF {
            MESSAGE("Qulbutoké ennemi prend le type Normal !");
            MESSAGE("Qulbutoké ennemi prend le type Ténèbres !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change considers Struggle to be Normal type (Gen 1-4)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_4);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_STRUGGLE); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Lutte !");
        // turn 2
        ONE_OF {
            MESSAGE("Qulbutoké prend le type Acier !");
            MESSAGE("Qulbutoké prend le type Roche !");
            MESSAGE("Qulbutoké prend le type Spectre !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2 randomly changes the type of the user to a type that resists the last used target's move (Gen 5+)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMINOUS_WIND); MOVE(opponent, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké utilise Vent Mauvais !");
        // turn 1
        ONE_OF {
            MESSAGE("Qulbutoké ennemi prend le type Normal !");
            MESSAGE("Qulbutoké ennemi prend le type Ténèbres !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change considers status moves (Gen 5+)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CURSE); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Malédiction !");
        // turn 2
        ONE_OF {
            MESSAGE("Qulbutoké prend le type Normal !");
            MESSAGE("Qulbutoké prend le type Ténèbres !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change considers the type of moves called by other moves")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_OMINOUS_WIND); MOVE(opponent, MOVE_MIRROR_MOVE); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Mimique !");
        // turn 2
        ONE_OF {
            MESSAGE("Qulbutoké prend le type Normal !");
            MESSAGE("Qulbutoké prend le type Ténèbres !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change considers dynamic type moves")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HAIL); MOVE(opponent, MOVE_WEATHER_BALL); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Ball'Météo !");
        // turn 2
        ONE_OF {
            MESSAGE("Qulbutoké prend le type Acier !");
            MESSAGE("Qulbutoké prend le type Feu !");
            MESSAGE("Qulbutoké prend le type Eau !");
            MESSAGE("Qulbutoké prend le type Glace !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change considers move types changed by Normalize and Electrify")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_NORMALIZE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ELECTRIFY); MOVE(opponent, MOVE_POUND); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
        TURN { MOVE(player, MOVE_WATER_GUN); MOVE(opponent, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké utilise Électrisation !");
        MESSAGE("Qulbutoké ennemi utilise Écras'Face !");
        // turn 2
        ONE_OF {
            MESSAGE("Qulbutoké prend le type Sol !");
            MESSAGE("Qulbutoké prend le type Dragon !");
            MESSAGE("Qulbutoké prend le type Plante !");
            MESSAGE("Qulbutoké prend le type Électrik !");
        }
        // turn 3
        MESSAGE("Qulbutoké utilise Pistolet à O !");
        ONE_OF {
            MESSAGE("Qulbutoké ennemi prend le type Acier !");
            MESSAGE("Qulbutoké ennemi prend le type Roche !");
            MESSAGE("Qulbutoké ennemi prend le type Spectre !");
        }
    }
}

SINGLE_BATTLE_TEST("Conversion 2's type change fails targeting Struggle (Gen 5+)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_STRUGGLE); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Lutte !");
        // turn 2
        MESSAGE("Qulbutoké utilise Conversion 2 !");
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Conversion 2 fails if the move used is of typeless damage (Gen 5+)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ENTEI);
    } WHEN {
        TURN { MOVE(opponent, MOVE_BURN_UP); }
        TURN { MOVE(opponent, MOVE_REVELATION_DANCE); }
        TURN { MOVE(player, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Entei ennemi utilise Flamme Ultime !");
        // turn 2
        MESSAGE("Entei ennemi utilise Danse Éveil !");
        // turn 3
        MESSAGE("Qulbutoké utilise Conversion 2 !");
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Conversion 2 fails if the targeted move is Stellar Type")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { TeraType(TYPE_STELLAR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TERA_BLAST, gimmick: GIMMICK_TERA); MOVE(opponent, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké utilise Téra Explosion !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TERA_BLAST, player);
        // turn 1
        MESSAGE("Qulbutoké ennemi utilise Conversion 2 !");
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Conversion 2 fails if used by a Terastallized Pokemon")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { TeraType(TYPE_PSYCHIC); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_CONVERSION_2, gimmick: GIMMICK_TERA); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Conversion 2 !");
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Conversion 2 fails if last hit by a Stellar-type move (Gen 1-4)")
{
    GIVEN {
        WITH_CONFIG(B_UPDATED_CONVERSION_2, GEN_4);
        PLAYER(SPECIES_WOBBUFFET) { TeraType(TYPE_STELLAR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TERA_BLAST, gimmick: GIMMICK_TERA); MOVE(opponent, MOVE_CONVERSION_2); }
    } SCENE {
        // turn 1
        MESSAGE("Qulbutoké utilise Téra Explosion !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TERA_BLAST, player);
        // turn 2
        MESSAGE("Qulbutoké ennemi utilise Conversion 2 !");
        MESSAGE("Mais cela échoue !");
    }
}
