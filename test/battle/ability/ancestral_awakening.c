#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetSpeciesAbility(SPECIES_NINETALES_ANCESTRAL, 0) == ABILITY_ANCESTRAL_AWAKENING);
}

SINGLE_BATTLE_TEST("Ancestral Awakening bounces back status moves")
{
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
    } WHEN {
        TURN { MOVE(player, MOVE_TOXIC); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_ANCESTRAL_AWAKENING);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_TOXIC, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TOXIC, opponent);
        STATUS_ICON(player, badPoison: TRUE);
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening bounces back Stealth Rock")
{
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
    } WHEN {
        TURN { MOVE(player, MOVE_STEALTH_ROCK); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_ANCESTRAL_AWAKENING);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STEALTH_ROCK, opponent);
    } THEN {
        EXPECT(IsHazardOnSide(B_SIDE_PLAYER, HAZARDS_STEALTH_ROCK));
        EXPECT(!IsHazardOnSide(B_SIDE_OPPONENT, HAZARDS_STEALTH_ROCK));
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening prevents status damage")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
    } SCENE {
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening prevents entry hazard damage")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_STEALTH_ROCK; }
    PARAMETRIZE { move = MOVE_SPIKES; }
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
        TURN { SWITCH(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening prevents recoil and Life Orb damage")
{
    enum Move move;
    enum Item item;
    PARAMETRIZE { move = MOVE_FLARE_BLITZ; item = ITEM_NONE; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER; item = ITEM_LIFE_ORB; }
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening does not prevent direct damage")
{
    GIVEN {
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Awakening is ignored by Mold Breaker")
{
    GIVEN {
        PLAYER(SPECIES_PINSIR) { Ability(ABILITY_MOLD_BREAKER); }
        OPPONENT(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
    } WHEN {
        TURN { MOVE(player, MOVE_TOXIC); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TOXIC, player);
        STATUS_ICON(opponent, badPoison: TRUE);
        NONE_OF {
            ABILITY_POPUP(opponent, ABILITY_ANCESTRAL_AWAKENING);
            HP_BAR(opponent); // Magic Guard still applies at the end of the turn
        }
    }
}

AI_SINGLE_BATTLE_TEST("AI does not use status moves against Ancestral Awakening")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_NINETALES_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_AWAKENING); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_TOXIC, MOVE_THUNDER_WAVE, MOVE_SCRATCH); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_SCRATCH); }
    }
}
