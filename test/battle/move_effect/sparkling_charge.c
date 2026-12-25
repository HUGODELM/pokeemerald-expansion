#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_SPARKLING_CHARGE) == EFFECT_SPARKLING_CHARGE);
    ASSUME(GetMoveType(MOVE_SPARKLING_CHARGE) == TYPE_ELECTRIC);
    ASSUME(GetMoveArgType(MOVE_SPARKLING_CHARGE) == TYPE_FIRE);
    ASSUME(GetMoveCategory(MOVE_SPARKLING_CHARGE) == DAMAGE_CATEGORY_PHYSICAL);
}

TEST("Sparkling Charge combines the effectiveness of Electric and Fire")
{
    static const struct { enum Type type; uq4_12_t expected; } sCases[] =
    {
        { TYPE_FLYING, UQ_4_12(2.0) },
        { TYPE_ICE, UQ_4_12(2.0) },
        { TYPE_BUG, UQ_4_12(2.0) },
        { TYPE_STEEL, UQ_4_12(2.0) },
        { TYPE_WATER, UQ_4_12(1.0) },
        { TYPE_GRASS, UQ_4_12(1.0) },
        { TYPE_NORMAL, UQ_4_12(1.0) },
        { TYPE_FIGHTING, UQ_4_12(1.0) },
        { TYPE_POISON, UQ_4_12(1.0) },
        { TYPE_GHOST, UQ_4_12(1.0) },
        { TYPE_PSYCHIC, UQ_4_12(1.0) },
        { TYPE_DARK, UQ_4_12(1.0) },
        { TYPE_FAIRY, UQ_4_12(1.0) },
        { TYPE_FIRE, UQ_4_12(0.5) },
        { TYPE_ELECTRIC, UQ_4_12(0.5) },
        { TYPE_ROCK, UQ_4_12(0.5) },
        { TYPE_DRAGON, UQ_4_12(0.25) },
        { TYPE_GROUND, UQ_4_12(0.0) },
    };

    for (u32 j = 0; j < ARRAY_COUNT(sCases); j++)
    {
        struct DamageContext ctx = {0};
        ctx.battlerAtk = B_BATTLER_0;
        ctx.battlerDef = B_BATTLER_1;
        ctx.move = ctx.chosenMove = ctx.baseMove = MOVE_SPARKLING_CHARGE;
        ctx.moveType = TYPE_ELECTRIC;
        gBattleMons[B_BATTLER_1].types[0] = sCases[j].type;
        gBattleMons[B_BATTLER_1].types[1] = sCases[j].type;
        gBattleMons[B_BATTLER_1].types[2] = TYPE_MYSTERY;

        EXPECT_EQ(CalcTypeEffectivenessMultiplier(&ctx), sCases[j].expected);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge is absorbed by Volt Absorb but not by Flash Fire")
{
    bool32 absorbed;
    PARAMETRIZE { absorbed = TRUE; }
    PARAMETRIZE { absorbed = FALSE; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); Moves(MOVE_SPARKLING_CHARGE); HP(185); MaxHP(185); }
        OPPONENT(absorbed ? SPECIES_JOLTEON : SPECIES_NINETALES) { Ability(absorbed ? ABILITY_VOLT_ABSORB : ABILITY_FLASH_FIRE); HP(999); MaxHP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } THEN {
        EXPECT_EQ(opponent->hp == 999, absorbed);
        EXPECT_EQ(opponent->status1, absorbed ? STATUS1_NONE : STATUS1_PARALYSIS);
        EXPECT_EQ(player->hp, absorbed ? 185 : 185 - (999 - opponent->hp) * 15 / 100);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge paralyzes the target, or burns it if it cannot be paralyzed")
{
    enum Species species;
    enum Ability ability;
    u32 status;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; ability = ABILITY_SHADOW_TAG; status = STATUS1_PARALYSIS; }
    PARAMETRIZE { species = SPECIES_PIKACHU; ability = ABILITY_STATIC; status = STATUS1_BURN; } // Electric type
    PARAMETRIZE { species = SPECIES_PERSIAN; ability = ABILITY_LIMBER; status = STATUS1_BURN; }
    PARAMETRIZE { species = SPECIES_SANDSHREW; ability = ABILITY_SAND_VEIL; status = STATUS1_BURN; } // Ground type, no damage
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Moves(MOVE_SPARKLING_CHARGE); }
        OPPONENT(species) { Ability(ability); HP(999); MaxHP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } THEN {
        EXPECT_EQ(opponent->status1, status);
        if (species == SPECIES_SANDSHREW)
            EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge does not burn a target that cured its paralysis")
{
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Moves(MOVE_SPARKLING_CHARGE); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(999); MaxHP(999); Item(ITEM_CHERI_BERRY); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge has no effect if the target is protected")
{
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Moves(MOVE_SPARKLING_CHARGE); HP(100); MaxHP(185); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PROTECT); MOVE(player, MOVE_SPARKLING_CHARGE); }
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
        EXPECT_EQ(player->hp, 100);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge heals 50% of max HP without ability cost if it beats the last foe")
{
    u32 hp, expectedHp;
    PARAMETRIZE { hp = 60; expectedHp = 60 + 92; }
    PARAMETRIZE { hp = 1; expectedHp = 1 + 92; } // the cost would have made it faint
    PARAMETRIZE { hp = 150; expectedHp = 185; }
    PARAMETRIZE { hp = 185; expectedHp = 185; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); Moves(MOVE_SPARKLING_CHARGE); HP(hp); MaxHP(185); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPARKLING_CHARGE, player);
        NOT ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
    } THEN {
        EXPECT_EQ(player->hp, expectedHp);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge pays the ability cost and does not heal if a foe is left")
{
    u32 foeHp;
    PARAMETRIZE { foeHp = 1; }   // beaten, but there is another one
    PARAMETRIZE { foeHp = 999; } // survives
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); Moves(MOVE_SPARKLING_CHARGE); HP(185); MaxHP(185); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(foeHp); MaxHP(999); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        if (foeHp == 1)
            TURN { MOVE(player, MOVE_SPARKLING_CHARGE); SEND_OUT(opponent, 1); }
        else
            TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
    } THEN {
        // Beaten foe: only 1 HP of damage was dealt, so the cost is the minimum
        EXPECT_EQ(player->hp, foeHp == 1 ? 185 - 1 : 185 - (999 - opponent->hp) * 15 / 100);
    }
}

DOUBLE_BATTLE_TEST("Sparkling Charge only heals in a double battle if both foes are beaten")
{
    bool32 bothBeaten;
    PARAMETRIZE { bothBeaten = FALSE; }
    PARAMETRIZE { bothBeaten = TRUE; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); Moves(MOVE_SPARKLING_CHARGE); HP(60); MaxHP(185); Speed(1); }
        PLAYER(SPECIES_WYNAUT) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Speed(5); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Speed(4); }
    } WHEN {
        if (bothBeaten)
            TURN { MOVE(playerRight, MOVE_SCRATCH, target: opponentRight); MOVE(playerLeft, MOVE_SPARKLING_CHARGE, target: opponentLeft); }
        else
            TURN { MOVE(playerLeft, MOVE_SPARKLING_CHARGE, target: opponentLeft); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, bothBeaten ? 60 + 92 : 60 - 1);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge makes contact")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_ROCKY_HELMET].holdEffect == HOLD_EFFECT_ROCKY_HELMET);
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); Moves(MOVE_SPARKLING_CHARGE); HP(185); MaxHP(185); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(999); MaxHP(999); Item(ITEM_ROCKY_HELMET); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPARKLING_CHARGE); }
    } THEN {
        EXPECT_EQ(player->hp, 185 - 185 / 6 - (999 - opponent->hp) * 15 / 100);
    }
}

SINGLE_BATTLE_TEST("Sparkling Charge replaces the chosen move when the ultimate move button is used")
{
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Moves(MOVE_THUNDER_FANG); Item(ITEM_ANCESTORS_SPARK); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(999); MaxHP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_FANG, gimmick: GIMMICK_ULTIMATE_MOVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPARKLING_CHARGE, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->pp[0], GetMovePP(MOVE_THUNDER_FANG));
    }
}
