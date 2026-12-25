#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetSpeciesAbility(SPECIES_ARCANINE_ANCESTRAL, 0) == ABILITY_ANCESTRAL_ASSAULT);
    ASSUME(GetMoveType(MOVE_ROCK_THROW) == TYPE_ROCK);
    ASSUME(GetMoveType(MOVE_MUD_SLAP) == TYPE_GROUND);
    ASSUME(GetMoveEffect(MOVE_FLARE_BLITZ) == EFFECT_RECOIL);
    ASSUME(GetMoveRecoil(MOVE_FLARE_BLITZ) == 33);
}

SINGLE_BATTLE_TEST("Ancestral Assault gives immunity to Ground and Rock moves")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_MUD_SLAP; }
    PARAMETRIZE { move = MOVE_ROCK_THROW; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault immunities are ignored by Mold Breaker")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_MUD_SLAP; }
    PARAMETRIZE { move = MOVE_ROCK_THROW; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); }
        OPPONENT(SPECIES_PINSIR) { Ability(ABILITY_MOLD_BREAKER); }
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault prevents Stealth Rock and Spikes damage")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_STEALTH_ROCK; }
    PARAMETRIZE { move = MOVE_SPIKES; }
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
        TURN { SWITCH(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        NOT HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault boosts physical and special moves by 10%", s16 damage)
{
    enum Ability ability;
    enum Move move;
    PARAMETRIZE { move = MOVE_SCRATCH; ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { move = MOVE_SCRATCH; ability = ABILITY_ANCESTRAL_ASSAULT; }
    PARAMETRIZE { move = MOVE_SWIFT; ability = ABILITY_FLASH_FIRE; }
    PARAMETRIZE { move = MOVE_SWIFT; ability = ABILITY_ANCESTRAL_ASSAULT; }
    GIVEN {
        ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
        ASSUME(GetMoveCategory(MOVE_SWIFT) == DAMAGE_CATEGORY_SPECIAL);
        PLAYER(ability == ABILITY_FLASH_FIRE ? SPECIES_ARCANINE : SPECIES_ARCANINE_ANCESTRAL) { Ability(ability); Attack(300); SpAttack(300); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.1), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, UQ_4_12(1.1), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault costs 15% of the damage dealt, whatever the user's max HP")
{
    u32 maxHp;
    s16 damage, cost;
    PARAMETRIZE { maxHp = 185; }
    PARAMETRIZE { maxHp = 500; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); HP(maxHp); MaxHP(maxHp); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(900); MaxHP(900); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
        ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
        HP_BAR(player, captureDamage: &cost);
    } THEN {
        EXPECT_GT(damage, 6);
        EXPECT_EQ(cost, damage * 15 / 100);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault costs at least 1 HP and can make the user faint")
{
    u32 hp;
    PARAMETRIZE { hp = 100; }
    PARAMETRIZE { hp = 1; }
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); HP(hp); MaxHP(185); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (hp == 1)
            TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(player, 1); SEND_OUT(opponent, 1); }
        else
            TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
        HP_BAR(player, hp: hp - 1);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault costs no HP if the move deals no damage")
{
    enum Move move;
    enum Move foeMove;
    enum Species species;
    bool32 hit;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; move = MOVE_THUNDER_FANG; foeMove = MOVE_CELEBRATE; hit = FALSE; } // miss
    PARAMETRIZE { species = SPECIES_WOBBUFFET; move = MOVE_SCRATCH; foeMove = MOVE_PROTECT; hit = TRUE; }
    PARAMETRIZE { species = SPECIES_GASTLY; move = MOVE_SCRATCH; foeMove = MOVE_CELEBRATE; hit = TRUE; } // immunity
    PARAMETRIZE { species = SPECIES_WOBBUFFET; move = MOVE_HOWL; foeMove = MOVE_CELEBRATE; hit = TRUE; } // status move
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); }
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(opponent, foeMove); MOVE(player, move, hit: hit); }
    } SCENE {
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
            HP_BAR(player);
        }
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault cost is paid once for a multi-hit move")
{
    s16 damage[2];
    GIVEN {
        ASSUME(GetMoveStrikeCount(MOVE_DOUBLE_KICK) == 2);
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); HP(185); MaxHP(185); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage[0]);
        HP_BAR(opponent, captureDamage: &damage[1]);
        ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
    } THEN {
        EXPECT_EQ(player->hp, 185 - (damage[0] + damage[1]) * 15 / 100);
    }
}

SINGLE_BATTLE_TEST("Ancestral Assault cost is added to the recoil of the move")
{
    s16 damage;
    s16 recoil;
    GIVEN {
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); HP(500); MaxHP(500); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(300); MaxHP(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLARE_BLITZ); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &recoil);
        NOT ABILITY_POPUP(player, ABILITY_ANCESTRAL_ASSAULT);
    } THEN {
        EXPECT_EQ(recoil, damage * 33 / 100 + damage * 15 / 100);
        EXPECT_EQ(player->hp, 500 - recoil);
    }
}

AI_SINGLE_BATTLE_TEST("AI does not use Ground or Rock moves against Ancestral Assault")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ARCANINE_ANCESTRAL) { Ability(ABILITY_ANCESTRAL_ASSAULT); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_SCRATCH); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_SCRATCH); }
    }
}
