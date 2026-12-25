#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_REFRESH) == EFFECT_REFRESH);
}

SINGLE_BATTLE_TEST("Refresh cures the user of burn, frostbite, poison, and paralysis")
{
    u32 status1;

    PARAMETRIZE { status1 = STATUS1_POISON; }
    PARAMETRIZE { status1 = STATUS1_BURN; }
    PARAMETRIZE { status1 = STATUS1_PARALYSIS; }
    PARAMETRIZE { status1 = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status1 = STATUS1_FROSTBITE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(status1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REFRESH, WITH_RNG(RNG_PARALYSIS, FALSE)); }
    } SCENE {
        switch (status1)
        {
            case STATUS1_POISON:
            case STATUS1_TOXIC_POISON:
                MESSAGE("Qulbutoké n'est plus empoisonné !");
                break;
            case STATUS1_BURN:
                MESSAGE("Qulbutoké n'est plus brûlé !");
                break;
            case STATUS1_PARALYSIS:
                MESSAGE("Qulbutoké n'est plus paralysé !");
                break;
            case STATUS1_FROSTBITE:
                MESSAGE("Qulbutoké n'a plus d'engelures !");
                break;
        }
        STATUS_ICON(player, none: TRUE);
    }
}

SINGLE_BATTLE_TEST("Refresh does not cure sleep when used by Sleep Talk")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SPORE) == EFFECT_NON_VOLATILE_STATUS);
        ASSUME(GetMoveNonVolatileStatus(MOVE_SPORE) == MOVE_EFFECT_SLEEP);
        ASSUME(GetMoveEffect(MOVE_SLEEP_TALK) == EFFECT_SLEEP_TALK);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SLEEP_TALK, MOVE_REFRESH); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPORE); MOVE(opponent, MOVE_SLEEP_TALK); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Spore !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, player);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, opponent);
        MESSAGE("Qulbutoké ennemi s'endort !");
        MESSAGE("Qulbutoké ennemi utilise Blabla Dodo !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_TALK, opponent);
        MESSAGE("Qulbutoké ennemi utilise Régénération !");
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_REFRESH, opponent);
            STATUS_ICON(opponent, none: TRUE);
        }
        MESSAGE("Mais cela échoue !");
    } THEN {
        EXPECT(opponent->status1 & STATUS1_SLEEP);
    }
}
