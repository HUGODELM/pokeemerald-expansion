#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveCategory(MOVE_WATER_GUN) != DAMAGE_CATEGORY_STATUS);
}

// Battle Bond transforms the Pokémon when fainting any battler(opposing or partner), unless it's the last Pokémon and the battle ends.
SINGLE_BATTLE_TEST("Battle Bond transforms player's Greninja - Singles")
{
    u32 monsCountPlayer, monsCountOpponent;

    PARAMETRIZE { monsCountPlayer = 1; monsCountOpponent = 1; }
    PARAMETRIZE { monsCountPlayer = 1; monsCountOpponent = 2; }
    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 1; }
    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 2; }

    GIVEN {
        WITH_CONFIG(B_BATTLE_BOND, GEN_8);
        PLAYER(SPECIES_GRENINJA_BATTLE_BOND);
        if (monsCountPlayer == 2) {
            PLAYER(SPECIES_WOBBUFFET);
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        if (monsCountOpponent == 2) {
            OPPONENT(SPECIES_WOBBUFFET);
        }
    } WHEN {
        if (monsCountOpponent == 2) {
            TURN { MOVE(player, MOVE_WATER_GUN); SEND_OUT(opponent, 1); }
        } else {
            TURN { MOVE(player, MOVE_WATER_GUN); }
        }

    } SCENE {
        HP_BAR(opponent);
        MESSAGE("Qulbutoké ennemi est K.O. !");
        if (monsCountOpponent != 1) {
            ABILITY_POPUP(player, ABILITY_BATTLE_BOND);
            MESSAGE("Amphinobi déborde d'énergie grâce au lien avec son Dresseur !");
            MESSAGE("Amphinobi devient Sachanobi !");
        } else {
            NONE_OF {
                ABILITY_POPUP(player, ABILITY_BATTLE_BOND);
                MESSAGE("Amphinobi déborde d'énergie grâce au lien avec son Dresseur !");
            }
        }
    } FINALLY {
        if (monsCountOpponent != 1) {
            EXPECT(player->species == SPECIES_GRENINJA_ASH);
            EXPECT_EQ(player->attack, 295);
            EXPECT_EQ(player->spAttack, 311);
            EXPECT_EQ(player->speed, 269);
        } else {
            EXPECT(player->species == SPECIES_GRENINJA_BATTLE_BOND);
        }
    }
}

SINGLE_BATTLE_TEST("Battle Bond transforms opponent's Greninja - Singles")
{
    u32 monsCountPlayer, monsCountOpponent;

    PARAMETRIZE { monsCountPlayer = 1; monsCountOpponent = 1; }
    PARAMETRIZE { monsCountPlayer = 1; monsCountOpponent = 2; }
    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 1; }
    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 2; }

    GIVEN {
        WITH_CONFIG(B_BATTLE_BOND, GEN_8);
        OPPONENT(SPECIES_GRENINJA_BATTLE_BOND);
        if (monsCountOpponent == 2) {
            OPPONENT(SPECIES_WOBBUFFET);
        }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        if (monsCountPlayer == 2) {
            PLAYER(SPECIES_WOBBUFFET);
        }
    } WHEN {
        if (monsCountPlayer == 2) {
            TURN { MOVE(opponent, MOVE_WATER_GUN); SEND_OUT(player, 1); }
        } else {
            TURN { MOVE(opponent, MOVE_WATER_GUN); }
        }

    } SCENE {
        HP_BAR(player);
        MESSAGE("Qulbutoké est K.O. !");
        if (monsCountPlayer != 1) {
            ABILITY_POPUP(opponent, ABILITY_BATTLE_BOND);
            MESSAGE("Amphinobi ennemi déborde d'énergie grâce au lien avec son Dresseur !");
            MESSAGE("Amphinobi ennemi devient Sachanobi !");
        } else {
            NONE_OF {
                ABILITY_POPUP(opponent, ABILITY_BATTLE_BOND);
                MESSAGE("Amphinobi ennemi déborde d'énergie grâce au lien avec son Dresseur !");
            }
        }
    } FINALLY {
        if (monsCountPlayer != 1) {
            EXPECT(opponent->species == SPECIES_GRENINJA_ASH);
        } else {
            EXPECT(opponent->species == SPECIES_GRENINJA_BATTLE_BOND);
        }
    }
}

DOUBLE_BATTLE_TEST("Battle Bond transforms player's Greninja when fainting its Ally")
{
    u32 monsCountPlayer, monsCountOpponent;

    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 2; }
    PARAMETRIZE { monsCountPlayer = 2; monsCountOpponent = 3; }
    PARAMETRIZE { monsCountPlayer = 3; monsCountOpponent = 2; }
    PARAMETRIZE { monsCountPlayer = 3; monsCountOpponent = 3; }

    GIVEN {
        WITH_CONFIG(B_BATTLE_BOND, GEN_8);
        PLAYER(SPECIES_GRENINJA_BATTLE_BOND);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        if (monsCountPlayer == 3) {
            PLAYER(SPECIES_WOBBUFFET);
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
        if (monsCountOpponent == 3) {
            OPPONENT(SPECIES_WOBBUFFET);
        }
    } WHEN {
        if (monsCountPlayer == 3) {
            TURN { MOVE(playerLeft, MOVE_WATER_GUN, target:playerRight); SEND_OUT(playerRight, 2); }
        } else {
            TURN { MOVE(playerLeft, MOVE_WATER_GUN, target:playerRight); }
        }

    } SCENE {
        HP_BAR(playerRight);
        MESSAGE("Qulbutoké est K.O. !");
        ABILITY_POPUP(playerLeft, ABILITY_BATTLE_BOND);
        MESSAGE("Amphinobi déborde d'énergie grâce au lien avec son Dresseur !");
        MESSAGE("Amphinobi devient Sachanobi !");
    } FINALLY {
        EXPECT(playerLeft->species == SPECIES_GRENINJA_ASH);
    }
}

SINGLE_BATTLE_TEST("Battle Bond increases Atk, SpAtk and Speed by 1 stage (Gen9+)")
{
    GIVEN {
        WITH_CONFIG(B_BATTLE_BOND, GEN_9);
        PLAYER(SPECIES_GRENINJA_BATTLE_BOND) { Ability(ABILITY_BATTLE_BOND); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); SEND_OUT(opponent, 1); }
    } SCENE {
        HP_BAR(opponent);
        MESSAGE("Qulbutoké ennemi est K.O. !");
        ABILITY_POPUP(player, ABILITY_BATTLE_BOND);
    } THEN {
        EXPECT(player->species != SPECIES_GRENINJA_ASH);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Battle Bond increases a Stat even if only one can be increased (Gen9+)")
{
    GIVEN {
        WITH_CONFIG(B_BATTLE_BOND, GEN_9);
        PLAYER(SPECIES_GRENINJA_BATTLE_BOND) { Ability(ABILITY_BATTLE_BOND); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_DRAGON_DANCE); }
        TURN { MOVE(player, MOVE_WATER_GUN); SEND_OUT(opponent, 1); }
    } SCENE {
        HP_BAR(opponent);
        MESSAGE("Qulbutoké ennemi est K.O. !");
        ABILITY_POPUP(player, ABILITY_BATTLE_BOND);
    } THEN {
        EXPECT(player->species != SPECIES_GRENINJA_ASH);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 6);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 6);
    }
}

SINGLE_BATTLE_TEST("Battle Bond Greninja can Mega Evolve into Mega Greninja")
{
    GIVEN {
        PLAYER(SPECIES_GRENINJA_BATTLE_BOND) { Ability(ABILITY_BATTLE_BOND); Item(ITEM_GRENINJITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT(player->species == SPECIES_GRENINJA_MEGA);
    }
}
