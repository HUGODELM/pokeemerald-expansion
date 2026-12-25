#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Disable works even if the target's last move failed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_SUCKER_PUNCH, target: playerRight);
            MOVE(opponentRight, MOVE_SUCKER_PUNCH, target: playerLeft);
            MOVE(playerRight, MOVE_FOLLOW_ME);
            MOVE(playerLeft, MOVE_DISABLE, target: opponentLeft);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOLLOW_ME, playerRight);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SUCKER_PUNCH, opponentLeft);
        MESSAGE("Mais cela échoue !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SUCKER_PUNCH, opponentRight);
        MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, playerLeft);
        MESSAGE("L'attaque Coup Bas est mise sous entrave pour Qulbutoké ennemi !");
    }
}

SINGLE_BATTLE_TEST("Disable prevents the target from using a random move (Gen 1)")
{
    PASSES_RANDOMLY(1, 3, RNG_DISABLE_MOVE);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_1);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_ICE_BEAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_THUNDERBOLT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_THUNDERBOLT, opponent);
    }
}

SINGLE_BATTLE_TEST("Disable prevents the target from using the last move used (Gen 2+)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
    }
}

SINGLE_BATTLE_TEST("Disable fails if one of the target's moves is already disabled")
{
    u32 config = GEN_LATEST;

    PARAMETRIZE { config = GEN_1; }
    PARAMETRIZE { config = GEN_2; }

    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, config);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_CELEBRATE, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(player, MOVE_DISABLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Disable fails if the target haven't used a move yet (Gen 2+)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_CELEBRATE, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
    }
}

SINGLE_BATTLE_TEST("Disable fails if the last move used was Struggle (Gen 2+)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); MovesWithPP({MOVE_SCRATCH, 1}, {MOVE_CELEBRATE, 40}); Item(ITEM_CHOICE_BAND); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); MOVE(player, MOVE_CELEBRATE); }
        TURN { FORCED_MOVE(opponent); MOVE(player, MOVE_DISABLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STRUGGLE, opponent);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
            MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        }
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Disable fails if the last move used was a Max Move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_DYNAMAX); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(opponent, MOVE_SLEEP_TALK); MOVE(player, MOVE_SPORE); }
        TURN { MOVE(opponent, MOVE_SLEEP_TALK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MAX_GUARD, opponent);
        MESSAGE("Qulbutoké utilise Entrave !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("Mais cela échoue !");
    }
}

SINGLE_BATTLE_TEST("Disabled moves can still be used via Sleep Talk")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_SLEEP_TALK, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(opponent, MOVE_SLEEP_TALK); MOVE(player, MOVE_SPORE); }
        TURN { MOVE(opponent, MOVE_SLEEP_TALK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_TALK, opponent);
        MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_TALK, opponent);
        NOT MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
    }
}

SINGLE_BATTLE_TEST("Disabled moves can still be used via Metronome")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_METRONOME, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(opponent, MOVE_METRONOME, WITH_RNG(RNG_METRONOME, MOVE_SCRATCH)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("Okéoké ennemi utilise Métronome !");
        NOT MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_METRONOME, opponent);
        MESSAGE("Métronome lance Griffe !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
    }
}

SINGLE_BATTLE_TEST("Disabled moves can still be used via Mirror Move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_DISABLE, MOVE_MIRROR_MOVE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_DISABLE); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(opponent, MOVE_MIRROR_MOVE); MOVE(player, MOVE_DISABLE); }
    } SCENE {
        MESSAGE("Okéoké ennemi utilise Entrave !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, opponent);
        MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Entrave est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Okéoké ennemi utilise Mimique !");
        NOT MESSAGE("Mais cela échoue !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIRROR_MOVE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, opponent);
        MESSAGE("L'attaque Entrave est mise sous entrave pour Qulbutoké !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("Entrave est sous entrave ! Qulbutoké ne peut pas l'utiliser !");
    }
}

SINGLE_BATTLE_TEST("Disable lasts 0-7 turns (Gen 1)")
{
    PASSES_RANDOMLY(1, 8, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_1);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_MOVE, 0)); MOVE(opponent, MOVE_SCRATCH); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable has a 1 in 8 chance for the target to still use its move (Gen 1)")
{
    PASSES_RANDOMLY(1, 8, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_1);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_MOVE, 0)); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
    }
}

SINGLE_BATTLE_TEST("Disable lasts 1-7 turns (Gen 2)")
{
    PASSES_RANDOMLY(1, 7, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 7 turns
    }
}

SINGLE_BATTLE_TEST("Disable lasts 2-5 turns (Gen 3)")
{
    PASSES_RANDOMLY(1, 4, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 1 turn
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 5 turns
    }
}

SINGLE_BATTLE_TEST("Disable lasts 4-7 turns (Gen 4)")
{
    PASSES_RANDOMLY(1, 4, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_4);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 1 turn
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 2 turns
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 3 turns
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable lasts 4 turns (Gen 5+)")
{
    PASSES_RANDOMLY(10, 10, RNG_DISABLE_TURNS);
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_5);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 1 turn
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 2 turns
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 3 turns
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable's timer only counts down when trying to use a move (Gen 1-2)")
{
    u32 config = GEN_LATEST;
    enum Move move = MOVE_NONE;

    PARAMETRIZE { config = GEN_1; move = MOVE_SCRATCH;      }
    PARAMETRIZE { config = GEN_1; move = MOVE_ROCK_SLIDE;   }
    PARAMETRIZE { config = GEN_1; move = MOVE_SING;         }
    //PARAMETRIZE { config = GEN_1; move = MOVE_WRAP;         } // TO DO: uncomment once Gen 1 Wrap is added
    PARAMETRIZE { config = GEN_2; move = MOVE_SCRATCH;      }
    PARAMETRIZE { config = GEN_2; move = MOVE_ROCK_SLIDE;   }
    PARAMETRIZE { config = GEN_2; move = MOVE_SING;         }

    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, config);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); Moves(move, MOVE_DISABLE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_TURNS, 2)); MOVE(opponent, MOVE_SCRATCH); }
        if (move == MOVE_ROCK_SLIDE)
            TURN { MOVE(player, move, secondaryEffect: TRUE); FORCED_MOVE(opponent); }
        else
            TURN { MOVE(player, move); FORCED_MOVE(opponent); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 1 turn
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        if (move == MOVE_SCRATCH)
            MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 2 turns
        else
            NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 2 turns
    }
}

DOUBLE_BATTLE_TEST("Disable's timer does not count down if a faster battler makes the target flinch (Gen 1)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_1);
        PLAYER(SPECIES_WOBBUFFET) { Speed(4); Moves(MOVE_FAKE_OUT, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { Speed(3); Moves(MOVE_DISABLE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_FAKE_OUT, target: opponentLeft);
            MOVE(playerRight, MOVE_DISABLE, target: opponentLeft, WITH_RNG(RNG_DISABLE_TURNS, 1));
            MOVE(opponentLeft, MOVE_SCRATCH, target: playerLeft);
        }
        TURN { FORCED_MOVE(opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FAKE_OUT, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, playerRight);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Qulbutoké ennemi !");
        NOT MESSAGE("L'attaque de Qulbutoké ennemi n'est plus sous entrave !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STRUGGLE, opponentLeft);
        MESSAGE("L'attaque de Qulbutoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable's timer counts a turn spent fully paralyzed (Gen 2)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); Moves(MOVE_DISABLE, MOVE_THUNDER_WAVE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_WAVE); MOVE(opponent, MOVE_SCRATCH, WITH_RNG(RNG_PARALYSIS, FALSE)); }
        TURN { MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_TURNS, 2)); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE, WITH_RNG(RNG_PARALYSIS, TRUE)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THUNDER_WAVE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        MESSAGE("Okéoké ennemi est paralysé ! Il ne peut pas attaquer !");
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable's timer counts a forced move attempt after a slower Disable (Gen 1-2)")
{
    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_2);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); Moves(MOVE_DISABLE); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_ROLLOUT); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ROLLOUT); MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_TURNS, 1)); }
        TURN { SKIP_TURN(opponent); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ROLLOUT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Roulade est mise sous entrave pour Okéoké ennemi !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
        MESSAGE("Roulade est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !");
    }
}

SINGLE_BATTLE_TEST("Disable's timer counts down regardless of the action (Gen 3+)")
{
    enum Move move = MOVE_NONE;

    PARAMETRIZE { move = MOVE_SCRATCH;      }
    PARAMETRIZE { move = MOVE_ROCK_SLIDE;   }
    PARAMETRIZE { move = MOVE_SING;         }
    PARAMETRIZE { move = MOVE_ICE_BEAM;     }
    PARAMETRIZE { move = MOVE_THUNDERBOLT;  }

    GIVEN {
        WITH_CONFIG(B_DISABLE_TURNS, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); Moves(move, MOVE_DISABLE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); Moves(MOVE_CELEBRATE, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_DISABLE, WITH_RNG(RNG_DISABLE_TURNS, 2)); MOVE(opponent, MOVE_SCRATCH); }
        switch (move)
        {
        case MOVE_ICE_BEAM:
            TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE, WITH_RNG(RNG_FROZEN, FALSE)); }
            break;
        case MOVE_THUNDERBOLT:
            TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE, WITH_RNG(RNG_PARALYSIS, FALSE)); }
            break;
        default:
            TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
            break;
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent); // 0 turns
        MESSAGE("Griffe est sous entrave ! Okéoké ennemi ne peut pas l'utiliser !");
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 1 turn
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 2 turns
    }
}

SINGLE_BATTLE_TEST("Baton Pass doesn't pass Disable's effect")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); Moves(MOVE_DISABLE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_SCRATCH, MOVE_BATON_PASS); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); Moves(MOVE_SCRATCH, MOVE_BATON_PASS); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); MOVE(player, MOVE_DISABLE); }
        TURN { MOVE(opponent, MOVE_BATON_PASS, partyIndex:1); }
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DISABLE, player);
        MESSAGE("L'attaque Griffe est mise sous entrave pour Okéoké ennemi !");
        MESSAGE("Okéoké ennemi utilise Relais !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BATON_PASS, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("Okéoké ennemi utilise Griffe !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("Okéoké ennemi utilise Griffe !");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        NOT MESSAGE("L'attaque de Okéoké ennemi n'est plus sous entrave !"); // 4 turns
    }
}

TO_DO_BATTLE_TEST("Disable's effect persists when an affected move is taught over following a level up (Gen1)");
