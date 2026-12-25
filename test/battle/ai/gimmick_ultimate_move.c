#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

#define ULTIMATE_AI_FLAGS (AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_OMNISCIENT)

AI_SINGLE_BATTLE_TEST("AI keeps its ultimate move if the regular move is enough, uses it if only the ultimate move KOs")
{
    enum Species species;
    enum Move move;
    u32 hp;
    enum Gimmick gimmick;
    PARAMETRIZE { species = SPECIES_INFERNAPE_ANCESTRAL; move = MOVE_MACH_PUNCH;   hp = 1;   gimmick = GIMMICK_NONE; }
    PARAMETRIZE { species = SPECIES_NINETALES_ANCESTRAL; move = MOVE_EMBER;        hp = 1;   gimmick = GIMMICK_NONE; }
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  move = MOVE_THUNDER_FANG; hp = 1;   gimmick = GIMMICK_NONE; }
    PARAMETRIZE { species = SPECIES_INFERNAPE_ANCESTRAL; move = MOVE_MACH_PUNCH;   hp = 450; gimmick = GIMMICK_ULTIMATE_MOVE; }
    PARAMETRIZE { species = SPECIES_NINETALES_ANCESTRAL; move = MOVE_EMBER;        hp = 450; gimmick = GIMMICK_ULTIMATE_MOVE; }
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  move = MOVE_THUNDER_FANG; hp = 450; gimmick = GIMMICK_ULTIMATE_MOVE; }
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(hp); MaxHP(500); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Item(ITEM_ANCESTORS_SPARK); Moves(move); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, move, gimmick: gimmick); SEND_OUT(player, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("AI keeps its ultimate move if the target is immune")
{
    enum Species species, target;
    enum Move move;
    PARAMETRIZE { species = SPECIES_INFERNAPE_ANCESTRAL; move = MOVE_MACH_PUNCH;    target = SPECIES_CLEFABLE; }
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  move = MOVE_FLAME_WHEEL;   target = SPECIES_SANDSLASH; }
    PARAMETRIZE { species = SPECIES_NINETALES_ANCESTRAL; move = MOVE_ICY_WIND;      target = SPECIES_NINETALES; } // Flash Fire
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        ASSUME(GetSpeciesType(SPECIES_CLEFABLE, 0) == TYPE_FAIRY);
        PLAYER(target) { Moves(MOVE_CELEBRATE); if (target == SPECIES_NINETALES) Ability(ABILITY_FLASH_FIRE); }
        OPPONENT(species) { Item(ITEM_ANCESTORS_SPARK); Moves(move); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, move, gimmick: GIMMICK_NONE); }
    }
}

AI_SINGLE_BATTLE_TEST("AI weighs the cost of its ultimate move if the target survives")
{
    enum Species species;
    u32 hp, targetHp;
    enum Gimmick gimmick;
    PARAMETRIZE { species = SPECIES_INFERNAPE_ANCESTRAL; hp = 101; targetHp = 999; gimmick = GIMMICK_ULTIMATE_MOVE; }
    PARAMETRIZE { species = SPECIES_INFERNAPE_ANCESTRAL; hp = 100; targetHp = 999; gimmick = GIMMICK_NONE; }
    PARAMETRIZE { species = SPECIES_NINETALES_ANCESTRAL; hp = 300; targetHp = 999; gimmick = GIMMICK_NONE; }
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  hp = 150; targetHp = 999; gimmick = GIMMICK_ULTIMATE_MOVE; }
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  hp = 75;  targetHp = 999; gimmick = GIMMICK_NONE; } // recoil: 15 % of at least 500
    PARAMETRIZE { species = SPECIES_ARCANINE_ANCESTRAL;  hp = 300; targetHp = 1500; gimmick = GIMMICK_NONE; } // less than half
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(targetHp); MaxHP(1500); Moves(MOVE_CELEBRATE); }
        OPPONENT(species) { HP(hp); MaxHP(300); Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: gimmick); }
    }
}

AI_SINGLE_BATTLE_TEST("AI uses its ultimate move before fainting, only if it moves first")
{
    u32 speed;
    enum Gimmick gimmick;
    PARAMETRIZE { speed = 20; gimmick = GIMMICK_ULTIMATE_MOVE; }
    PARAMETRIZE { speed = 5;  gimmick = GIMMICK_NONE; }
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(999); MaxHP(999); Speed(10); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { HP(1); Speed(speed); Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: gimmick); EXPECT_SEND_OUT(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("AI uses Sparkling Charge on the last foe if it KOs, even if the regular move is enough")
{
    bool32 lastFoe;
    PARAMETRIZE { lastFoe = TRUE; }
    PARAMETRIZE { lastFoe = FALSE; }
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Moves(MOVE_CELEBRATE); }
        if (!lastFoe)
            PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ARCANINE_ANCESTRAL) { Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_THUNDER_FANG); }
    } WHEN {
        if (lastFoe)
            TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_THUNDER_FANG, gimmick: GIMMICK_ULTIMATE_MOVE); }
        else
            TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_THUNDER_FANG, gimmick: GIMMICK_NONE); SEND_OUT(player, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("AI does not waste its ultimate move on a Substitute")
{
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(800); MaxHP(800); Moves(MOVE_SUBSTITUTE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SUBSTITUTE); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: GIMMICK_NONE); }
        // 600 HP left: the ultimate move would KO without the Substitute
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: GIMMICK_NONE); }
    }
}

AI_SINGLE_BATTLE_TEST("AI does not waste its ultimate move on a target in the air")
{
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        PLAYER(SPECIES_WOBBUFFET) { HP(650); MaxHP(999); Speed(10); Moves(MOVE_FLY, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { Speed(20); Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLY); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: GIMMICK_NONE); } // too many HP for a KO
        TURN { SKIP_TURN(player); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: GIMMICK_NONE); } // in the air
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_TACKLE, gimmick: GIMMICK_ULTIMATE_MOVE); SEND_OUT(player, 1); }
    }
}

AI_DOUBLE_BATTLE_TEST("AI aims its ultimate move at the foe it was evaluated against")
{
    GIVEN {
        AI_FLAGS(ULTIMATE_AI_FLAGS);
        ASSUME(GetMoveTarget(MOVE_HEAT_WAVE) == TARGET_BOTH);
        PLAYER(SPECIES_NINETALES) { Ability(ABILITY_FLASH_FIRE); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { HP(500); MaxHP(500); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_INFERNAPE_ANCESTRAL) { Item(ITEM_ANCESTORS_SPARK); Moves(MOVE_HEAT_WAVE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE); EXPECT_MOVE(opponentLeft, MOVE_HEAT_WAVE, target: playerRight, gimmick: GIMMICK_ULTIMATE_MOVE); SEND_OUT(playerRight, 2); }
    }
}
