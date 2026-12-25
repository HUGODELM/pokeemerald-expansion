#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_TELEKINESIS) == EFFECT_TELEKINESIS);
}

SINGLE_BATTLE_TEST("Telekinesis makes the target unable to avoid any attacks made against it")
{
    GIVEN {
        #if B_MINIMIZE_EVASION >= GEN_5
        ASSUME_STAT_CHANGE(MOVE_MINIMIZE, evasion: +2);
        #else
        ASSUME_STAT_CHANGE(MOVE_MINIMIZE, evasion: +1);
        #endif
        ASSUME(GetMoveAccuracy(MOVE_SCREECH) < 100);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_TELEKINESIS); MOVE(opponent, MOVE_MINIMIZE); }
        TURN { MOVE(player, MOVE_SCREECH, hit:FALSE); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Lévikinésie !");
        MESSAGE("Okéoké ennemi est projeté dans les airs !");
        MESSAGE("Okéoké ennemi utilise Lilliput !");
        MESSAGE("Qulbutoké utilise Grincement !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCREECH, player);
        NOT MESSAGE("Okéoké ennemi évite l'attaque !");
    }
}

SINGLE_BATTLE_TEST("Telekinesis ends after 3 turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_TELEKINESIS); }
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Qulbutoké utilise Lévikinésie !");
        MESSAGE("Okéoké ennemi est projeté dans les airs !");
        MESSAGE("Qulbutoké utilise Célébration !");
        MESSAGE("Qulbutoké utilise Célébration !");
        MESSAGE("Okéoké ennemi est libéré de la télékinésie !");
    }
}

SINGLE_BATTLE_TEST("Telekinesis makes the target immune to Ground-type attacks")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_BULLDOZE) == TYPE_GROUND);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_BULLDOZE); }
        TURN { MOVE(player, MOVE_TELEKINESIS); }
        TURN { MOVE(player, MOVE_BULLDOZE); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Piétisol !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLDOZE, player);
        HP_BAR(opponent);
        MESSAGE("Qulbutoké utilise Lévikinésie !");
        MESSAGE("Okéoké ennemi est projeté dans les airs !");
        MESSAGE("Qulbutoké utilise Piétisol !");
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLDOZE, player);
            HP_BAR(opponent);
        }
        MESSAGE("Ça n'affecte pas Okéoké ennemi…");
    }
}

SINGLE_BATTLE_TEST("Baton Pass passes Telekinesis's effect")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_BATON_PASS) == EFFECT_BATON_PASS);
        ASSUME(!IsTelekinesisBannedSpecies(SPECIES_WYNAUT));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_EEVEE);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_TELEKINESIS); }
        TURN { MOVE(opponent, MOVE_BATON_PASS); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT(opponent->volatiles.telekinesis);
        EXPECT_GT((u32)opponent->volatiles.telekinesisTimer, 0);
    }
}

SINGLE_BATTLE_TEST("Baton Pass removes Telekinesis's effect if the recipient can't be affected by it")
{
    enum Species species;

    PARAMETRIZE { species = SPECIES_DIGLETT; }
    PARAMETRIZE { species = SPECIES_DUGTRIO; }
    PARAMETRIZE { species = SPECIES_SANDYGAST; }
    PARAMETRIZE { species = SPECIES_PALOSSAND; }
    PARAMETRIZE { species = SPECIES_GENGAR_MEGA; }

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_BATON_PASS) == EFFECT_BATON_PASS);
        ASSUME(IsTelekinesisBannedSpecies(species));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_EEVEE);
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_TELEKINESIS); }
        TURN { MOVE(opponent, MOVE_BATON_PASS); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT(!opponent->volatiles.telekinesis);
        EXPECT_EQ((u32)opponent->volatiles.telekinesisTimer, 0);
    }
}
