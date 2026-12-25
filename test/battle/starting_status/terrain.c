#include "global.h"
#include "event_data.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("SetStartingStatus starts a chosen terrain at the beginning of battle and lasts infinitely long if it's defined as such")
{
    u16 terrain;

    PARAMETRIZE { terrain = STARTING_STATUS_GRASSY_TERRAIN; }
    PARAMETRIZE { terrain = STARTING_STATUS_PSYCHIC_TERRAIN; }
    PARAMETRIZE { terrain = STARTING_STATUS_MISTY_TERRAIN; }
    PARAMETRIZE { terrain = STARTING_STATUS_ELECTRIC_TERRAIN; }
    PARAMETRIZE { terrain = STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY; }

    SetStartingStatus(terrain);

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
        switch (terrain)
        {
        case STARTING_STATUS_GRASSY_TERRAIN:
            MESSAGE("Le terrain est couvert d'herbe !");
            break;
        case STARTING_STATUS_PSYCHIC_TERRAIN:
            MESSAGE("Le terrain semble étrange !");
            break;
        case STARTING_STATUS_MISTY_TERRAIN:
            MESSAGE("La brume recouvre le terrain !");
            break;
        case STARTING_STATUS_ELECTRIC_TERRAIN:
            MESSAGE("De l'électricité parcourt le terrain !");
            break;
        }
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
        if (terrain != STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY) {
            NONE_OF {
                ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
                MESSAGE("L'étrangeté disparaît du terrain !");
                MESSAGE("L'électricité disparaît du terrain.");
                MESSAGE("La brume disparaît du terrain.");
                MESSAGE("L'herbe disparaît du terrain.");
            }
        } else {
            MESSAGE("L'électricité disparaît du terrain.");
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
        }
    } THEN {
        ResetStartingStatuses();
    }
}

SINGLE_BATTLE_TEST("Terrain started after the one which started the battle lasts only 5 turns")
{
    bool32 viaMove;

    PARAMETRIZE { viaMove = TRUE; }
    PARAMETRIZE { viaMove = FALSE; }

    SetStartingStatus(STARTING_STATUS_ELECTRIC_TERRAIN);

    GIVEN {
        PLAYER(SPECIES_TAPU_BULU) { Ability(viaMove == TRUE ? ABILITY_TELEPATHY : ABILITY_GRASSY_SURGE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        // More than 5 turns
        TURN { MOVE(player, viaMove == TRUE ? MOVE_GRASSY_TERRAIN : MOVE_CELEBRATE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        // Electric Terrain at battle's start
        MESSAGE("De l'électricité parcourt le terrain !");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
        // Player uses Grassy Terrain
        if (viaMove) {
            MESSAGE("Tokotoro utilise Champ Herbu !");
            ANIMATION(ANIM_TYPE_MOVE, MOVE_GRASSY_TERRAIN, player);
            MESSAGE("L'herbe recouvre le terrain !");
        } else {
            ABILITY_POPUP(player, ABILITY_GRASSY_SURGE);
            MESSAGE("L'herbe recouvre le terrain !");
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
        }

        // 5 turns
        MESSAGE("Tokotoro utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("Tokotoro utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("Tokotoro utilise Célébration !");
        MESSAGE("Qulbutoké ennemi utilise Célébration !");

        MESSAGE("L'herbe disparaît du terrain.");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RESTORE_BG);
    } THEN {
        ResetStartingStatuses();
    }
}
