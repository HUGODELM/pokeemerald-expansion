#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_POLAR_BLAZE) == EFFECT_POLAR_BLAZE);
    ASSUME(GetMoveType(MOVE_POLAR_BLAZE) == TYPE_FIRE);
    ASSUME(GetMoveArgType(MOVE_POLAR_BLAZE) == TYPE_ICE);
}

TEST("Polar Blaze inverts the effectiveness of both of its types")
{
    static const struct { enum Type type; uq4_12_t expected; } sCases[] =
    {
        { TYPE_WATER, UQ_4_12(4.0) },
        { TYPE_FIRE, UQ_4_12(4.0) },
        { TYPE_ROCK, UQ_4_12(2.0) },
        { TYPE_GROUND, UQ_4_12(0.5) },
        { TYPE_FLYING, UQ_4_12(0.5) },
        { TYPE_BUG, UQ_4_12(0.5) },
        { TYPE_GRASS, UQ_4_12(0.25) },
        { TYPE_NORMAL, UQ_4_12(1.0) },
        { TYPE_FIGHTING, UQ_4_12(1.0) },
        { TYPE_POISON, UQ_4_12(1.0) },
        { TYPE_GHOST, UQ_4_12(1.0) },
        { TYPE_STEEL, UQ_4_12(1.0) },
        { TYPE_ELECTRIC, UQ_4_12(1.0) },
        { TYPE_PSYCHIC, UQ_4_12(1.0) },
        { TYPE_ICE, UQ_4_12(1.0) },
        { TYPE_DRAGON, UQ_4_12(1.0) },
        { TYPE_DARK, UQ_4_12(1.0) },
        { TYPE_FAIRY, UQ_4_12(1.0) },
    };

    for (u32 j = 0; j < ARRAY_COUNT(sCases); j++)
    {
        struct DamageContext ctx = {0};
        ctx.battlerAtk = B_BATTLER_0;
        ctx.battlerDef = B_BATTLER_1;
        ctx.move = ctx.chosenMove = ctx.baseMove = MOVE_POLAR_BLAZE;
        ctx.moveType = TYPE_FIRE;
        gBattleMons[B_BATTLER_1].types[0] = sCases[j].type;
        gBattleMons[B_BATTLER_1].types[1] = sCases[j].type;
        gBattleMons[B_BATTLER_1].types[2] = TYPE_MYSTERY;

        EXPECT_EQ(CalcTypeEffectivenessMultiplier(&ctx), sCases[j].expected);
    }
}

SINGLE_BATTLE_TEST("Polar Blaze lowers the user's five main stats by 4 and makes it recharge")
{
    u32 hp;
    PARAMETRIZE { hp = 1; }   // the target faints
    PARAMETRIZE { hp = 999; } // the target survives
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Moves(MOVE_POLAR_BLAZE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(hp); MaxHP(999); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (hp == 1)
            TURN { MOVE(player, MOVE_POLAR_BLAZE); SEND_OUT(opponent, 1); }
        else
            TURN { MOVE(player, MOVE_POLAR_BLAZE); }
        TURN { SKIP_TURN(player); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POLAR_BLAZE, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Polar Blaze has no drawback if the target is protected")
{
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Moves(MOVE_POLAR_BLAZE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PROTECT); MOVE(player, MOVE_POLAR_BLAZE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_POLAR_BLAZE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Polar Blaze is absorbed by Flash Fire")
{
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Moves(MOVE_POLAR_BLAZE); }
        OPPONENT(SPECIES_NINETALES) { Ability(ABILITY_FLASH_FIRE); }
    } WHEN {
        TURN { MOVE(player, MOVE_POLAR_BLAZE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_FLASH_FIRE);
        NOT HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Polar Blaze replaces the chosen move when the ultimate move button is used")
{
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Moves(MOVE_FLAMETHROWER); Item(ITEM_ANCESTORS_SPARK); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(999); MaxHP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLAMETHROWER, gimmick: GIMMICK_ULTIMATE_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POLAR_BLAZE, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 4);
        EXPECT_EQ(player->pp[0], GetMovePP(MOVE_FLAMETHROWER));
    }
}
