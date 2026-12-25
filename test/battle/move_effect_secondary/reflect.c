#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(MoveHasAdditionalEffectSelf(MOVE_BADDY_BAD, MOVE_EFFECT_REFLECT) == TRUE);
}

SINGLE_BATTLE_TEST("Baddy Bad sets up Reflect when it was succesful")
{
    bool32 moveSuccess;
    PARAMETRIZE { moveSuccess = FALSE; }
    PARAMETRIZE { moveSuccess = TRUE; }

    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(opponent, MOVE_SAND_ATTACK);
            MOVE(player, MOVE_BADDY_BAD, hit: moveSuccess);
        }
    } SCENE {
        if (moveSuccess == TRUE) {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_BADDY_BAD, player);
            MESSAGE("Protection protège votre équipe contre les attaques physiques !");
        } else {
            NONE_OF {
                ANIMATION(ANIM_TYPE_MOVE, MOVE_BADDY_BAD, player);
                MESSAGE("Protection protège votre équipe contre les attaques physiques !");
            }
        }
    }
}

SINGLE_BATTLE_TEST("Baddy Bad can still damage the target when Reflect is already set up")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_REFLECT) == EFFECT_REFLECT);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REFLECT); }
        TURN { MOVE(player, MOVE_BADDY_BAD); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REFLECT, player);
        MESSAGE("Protection protège votre équipe contre les attaques physiques !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BADDY_BAD, player);
        HP_BAR(opponent);
    }
}
