#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_REVIVAL_BLESSING) == EFFECT_REVIVAL_BLESSING);
}

SINGLE_BATTLE_TEST("Revival Blessing revives a chosen fainted party member for the player")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { HP(0); }
        PLAYER(SPECIES_WYNAUT) { HP(0); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REVIVAL_BLESSING, partyIndex:2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, player);
        MESSAGE("Okéoké est ranimé et prêt à se battre !");
    }
}

SINGLE_BATTLE_TEST("Revival Blessing revives a fainted party member for an opponent")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_RAICHU);
        OPPONENT(SPECIES_PICHU) { HP(0); }
        OPPONENT(SPECIES_PIKACHU) { HP(0); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_REVIVAL_BLESSING, partyIndex:1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, opponent);
        MESSAGE("Pichu est ranimé et prêt à se battre !");
    }
}

SINGLE_BATTLE_TEST("Revival Blessing revives Shedinja with 1 HP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_SHEDINJA) { HP(0); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REVIVAL_BLESSING, partyIndex: 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, player);
        MESSAGE("Munja est ranimé et prêt à se battre !");
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP), 1);
    }
}

SINGLE_BATTLE_TEST("Revival Blessing fails if no party members are fainted")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REVIVAL_BLESSING); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Second Souffle !");
        MESSAGE("Mais cela échoue !");
    }
}

DOUBLE_BATTLE_TEST("Revival Blessing doesn't prevent revived battlers from losing their turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT) { HP(1); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SCRATCH, target: opponentRight);
               MOVE(opponentLeft, MOVE_REVIVAL_BLESSING, partyIndex: 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, playerLeft);
        MESSAGE("Okéoké ennemi est K.O. !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, opponentLeft);
        MESSAGE("Okéoké est ranimé et prêt à se battre !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponentRight);
    }
}

DOUBLE_BATTLE_TEST("Revival Blessing correctly updates battler absent flags")
{
    GIVEN {
        PLAYER(SPECIES_SALAMENCE) { Level(40); }
        PLAYER(SPECIES_PIDGEOT) { Level(40); }
        OPPONENT(SPECIES_GEODUDE) { Level(5); Ability(ABILITY_ROCK_HEAD); }
        OPPONENT(SPECIES_STARLY) { Level(5); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE);
               MOVE(opponentRight, MOVE_REVIVAL_BLESSING, partyIndex: 0); }
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); }
    } SCENE {
        // Turn 1
        MESSAGE("Drattak utilise Séisme !");
        MESSAGE("Ça n'affecte pas Roucarnage…");
        MESSAGE("Ça n'affecte pas Étourmi ennemi…");
        HP_BAR(opponentLeft);
        MESSAGE("Racaillou ennemi est K.O. !");
        MESSAGE("Étourmi ennemi utilise Second Souffle !");
        MESSAGE("Racaillou est ranimé et prêt à se battre !"); // Should have prefix but it doesn't currently.
        // Turn 2
        MESSAGE("Drattak utilise Séisme !");
        MESSAGE("Ça n'affecte pas Roucarnage…");
        MESSAGE("Ça n'affecte pas Étourmi ennemi…");
        HP_BAR(opponentLeft);
        MESSAGE("Racaillou ennemi est K.O. !");
    }
}

SINGLE_BATTLE_TEST("Revival Blessing keeps Mimikyu Busted forms and Eiscue Noice in their current forms")
{
    enum Species species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_MIMIKYU_BUSTED;       ability = ABILITY_DISGUISE; }
    PARAMETRIZE { species = SPECIES_MIMIKYU_BUSTED_TOTEM; ability = ABILITY_DISGUISE; }
    PARAMETRIZE { species = SPECIES_EISCUE_NOICE;         ability = ABILITY_ICE_FACE; }

    GIVEN {
        ASSUME(GetMoveCategory(MOVE_CRUNCH) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(species) { HP(1); Ability(ability); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CRUNCH); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_REVIVAL_BLESSING, partyIndex: 0); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CRUNCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CRUNCH, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CRUNCH, opponent);
        NOT ABILITY_POPUP(player, ability);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Revival Blessing maintains Mega Evolution (Champions)")
{
    GIVEN {
        WITH_CONFIG(B_FAINTING_KEEPS_FORM, GEN_CHAMPIONS);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_RAICHU) { Item(ITEM_RAICHUNITE_Y); }
        OPPONENT(SPECIES_PAWMOT) { HP(1); }
        OPPONENT(SPECIES_PICHU) { HP(0); }
        OPPONENT(SPECIES_PIKACHU) { HP(0); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MEMENTO, gimmick: GIMMICK_MEGA); SEND_OUT(opponent, 1); }
        TURN { MOVE(opponent, MOVE_REVIVAL_BLESSING, partyIndex:0); MOVE(player, MOVE_TACKLE); SEND_OUT(opponent, 0); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, opponent);
        MESSAGE("Raichu est ranimé et prêt à se battre !");
    } THEN {
        EXPECT(opponent->species == SPECIES_RAICHU_MEGA_Y);
    }
}

SINGLE_BATTLE_TEST("Revival Blessing maintains Palafin Hero Form (Champions)")
{
    GIVEN {
        WITH_CONFIG(B_FAINTING_KEEPS_FORM, GEN_CHAMPIONS);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PALAFIN)  { HP(1); }
        OPPONENT(SPECIES_PAWMOT) { HP(1); }
        OPPONENT(SPECIES_PICHU) { HP(0); }
        OPPONENT(SPECIES_PIKACHU) { HP(0); }
    } WHEN {
        TURN { SWITCH(opponent, 1); }
        TURN { SWITCH(opponent, 0); }
        TURN { SEND_OUT(opponent, 1); MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(opponent, MOVE_REVIVAL_BLESSING, partyIndex:0); MOVE(player, MOVE_TACKLE); SEND_OUT(opponent, 0); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVIVAL_BLESSING, opponent);
        MESSAGE("Superdofin est ranimé et prêt à se battre !");
    } THEN {
        EXPECT(opponent->species == SPECIES_PALAFIN_HERO);
    }
}
