#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Healer cures adjacent ally's status condition 30% of the time (Gen9-)")
{
    u16 status;
    PARAMETRIZE { status = STATUS1_SLEEP; }
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_FREEZE; }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }
    PASSES_RANDOMLY(30, 100, RNG_HEALER);
    GIVEN {
        WITH_CONFIG(B_HEALER, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); }
        OPPONENT(SPECIES_CHANSEY) { Ability(ABILITY_HEALER); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_CELEBRATE, WITH_RNG(RNG_FROZEN, FALSE)); }
    } SCENE {
        switch (status)
        {
            case STATUS1_BURN:
                MESSAGE("Qulbutoké ennemi n'est plus brûlé !");
                break;
            case STATUS1_PARALYSIS:
                MESSAGE("Qulbutoké ennemi n'est plus paralysé !");
                break;
            case STATUS1_FROSTBITE:
                MESSAGE("Qulbutoké ennemi n'a plus d'engelures !");
                break;
            case STATUS1_FREEZE:
                MESSAGE("Qulbutoké ennemi n'est plus gelé !");
                break;
            case STATUS1_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_TOXIC_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_SLEEP:
                MESSAGE("Qulbutoké ennemi se réveille !");
                break;
        }
    }
}

DOUBLE_BATTLE_TEST("Healer cures adjacent ally's status condition 50% of the time (Champions)")
{
    u16 status;
    PARAMETRIZE { status = STATUS1_SLEEP; }
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_FREEZE; }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }
    PASSES_RANDOMLY(50, 100, RNG_HEALER);
    GIVEN {
        WITH_CONFIG(B_HEALER, GEN_CHAMPIONS);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); }
        OPPONENT(SPECIES_CHANSEY) { Ability(ABILITY_HEALER); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_CELEBRATE, WITH_RNG(RNG_FROZEN, FALSE)); }
    } SCENE {
        switch (status)
        {
            case STATUS1_BURN:
                MESSAGE("Qulbutoké ennemi n'est plus brûlé !");
                break;
            case STATUS1_PARALYSIS:
                MESSAGE("Qulbutoké ennemi n'est plus paralysé !");
                break;
            case STATUS1_FROSTBITE:
                MESSAGE("Qulbutoké ennemi n'a plus d'engelures !");
                break;
            case STATUS1_FREEZE:
                MESSAGE("Qulbutoké ennemi n'est plus gelé !");
                break;
            case STATUS1_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_TOXIC_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_SLEEP:
                MESSAGE("Qulbutoké ennemi se réveille !");
                break;
        }
    }
}

DOUBLE_BATTLE_TEST("Healer cures status condition before burn or poison damage is dealt (Gen9-)")
{
    u16 status;
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }
    PASSES_RANDOMLY(30, 100, RNG_HEALER);
    GIVEN {
        WITH_CONFIG(B_HEALER, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Status1(status); }
        OPPONENT(SPECIES_CHANSEY) { Ability(ABILITY_HEALER); }
    } WHEN {
        TURN {}
    } SCENE {
        NOT MESSAGE("Qulbutoké ennemi est K.O. !");
        switch (status)
        {
            case STATUS1_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_BURN:
                MESSAGE("Qulbutoké ennemi n'est plus brûlé !");
                break;
            case STATUS1_TOXIC_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_FROSTBITE:
                MESSAGE("Qulbutoké ennemi n'a plus d'engelures !");
                break;
        }
    }
}

DOUBLE_BATTLE_TEST("Healer cures status condition before burn or poison damage is dealt (Champions)")
{
    u16 status;
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_FROSTBITE; }
    PASSES_RANDOMLY(50, 100, RNG_HEALER);
    GIVEN {
        WITH_CONFIG(B_HEALER, GEN_CHAMPIONS);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Status1(status); }
        OPPONENT(SPECIES_CHANSEY) { Ability(ABILITY_HEALER); }
    } WHEN {
        TURN {}
    } SCENE {
        NOT MESSAGE("Qulbutoké ennemi est K.O. !");
        switch (status)
        {
            case STATUS1_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_BURN:
                MESSAGE("Qulbutoké ennemi n'est plus brûlé !");
                break;
            case STATUS1_TOXIC_POISON:
                MESSAGE("Qulbutoké ennemi n'est plus empoisonné !");
                break;
            case STATUS1_FROSTBITE:
                MESSAGE("Qulbutoké ennemi n'a plus d'engelures !");
                break;
        }
    }
}

// Triple battles
TO_DO_BATTLE_TEST("Healer has a 30% chance of curing each of its ally's status conditions independently");
