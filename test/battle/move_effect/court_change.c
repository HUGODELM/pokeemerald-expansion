#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_COURT_CHANGE) == EFFECT_COURT_CHANGE);
}

SINGLE_BATTLE_TEST("Court Change swaps entry hazard counts together with the hazard queues")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TOXIC_SPIKES); }
        TURN { MOVE(opponent, MOVE_COURT_CHANGE); }
    } THEN {
        EXPECT_EQ(gBattleStruct->hazardsQueue[B_SIDE_PLAYER][0], HAZARDS_TOXIC_SPIKES);
        EXPECT_EQ(gBattleStruct->hazardsQueue[B_SIDE_OPPONENT][0], HAZARDS_NONE);
        EXPECT_EQ(gBattleStruct->numHazards[B_SIDE_PLAYER], 1);
        EXPECT_EQ(gBattleStruct->numHazards[B_SIDE_OPPONENT], 0);
    }
}

DOUBLE_BATTLE_TEST("Court Change swaps entry hazards used by the opponent")
{
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_STICKY_WEB); MOVE(opponentRight, MOVE_STEALTH_ROCK); }
        TURN { MOVE(opponentLeft, MOVE_SPIKES); MOVE(opponentRight, MOVE_TOXIC_SPIKES); }
        TURN { MOVE(playerLeft, MOVE_COURT_CHANGE); }
        TURN { SWITCH(playerLeft, 2); SWITCH(opponentLeft, 2); }
    } SCENE {
        MESSAGE("Qulbutoké ennemi utilise Toile Gluante !");
        MESSAGE("Qulbutoké ennemi utilise Piège de Roc !");
        MESSAGE("Qulbutoké ennemi utilise Picots !");
        MESSAGE("Qulbutoké ennemi utilise Pics Toxik !");
        MESSAGE("Okéoké utilise Change-Côté !");
        MESSAGE("Okéoké échange les effets actifs des deux côtés du terrain !");
        SEND_IN_MESSAGE("Okéoké");
        NONE_OF {
            MESSAGE("Okéoké est pris dans une toile gluante !");
            MESSAGE("Des pierres pointues transpercent Okéoké !");
            MESSAGE("Okéoké est blessé par les picots !");
            MESSAGE("Okéoké est empoisonné !");
        }
        MESSAGE("2 envoie Qulbutoké !");
        MESSAGE("Qulbutoké ennemi est pris dans une toile gluante !");
        MESSAGE("Des pierres pointues transpercent Qulbutoké ennemi !");
        MESSAGE("Qulbutoké ennemi est blessé par les picots !");
        MESSAGE("Qulbutoké ennemi est empoisonné !");
    }
}

DOUBLE_BATTLE_TEST("Court Change swaps entry hazards used by the player")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_STICKY_WEB); MOVE(playerRight, MOVE_STEALTH_ROCK); }
        TURN { MOVE(playerLeft, MOVE_SPIKES); MOVE(playerRight, MOVE_TOXIC_SPIKES); }
        TURN { MOVE(opponentLeft, MOVE_COURT_CHANGE); }
        TURN { SWITCH(opponentLeft, 2); SWITCH(playerLeft, 2); }
    } SCENE {
        MESSAGE("Qulbutoké utilise Toile Gluante !");
        MESSAGE("Qulbutoké utilise Piège de Roc !");
        MESSAGE("Qulbutoké utilise Picots !");
        MESSAGE("Qulbutoké utilise Pics Toxik !");
        MESSAGE("Okéoké ennemi utilise Change-Côté !");
        MESSAGE("Okéoké ennemi échange les effets actifs des deux côtés du terrain !");
        SEND_IN_MESSAGE("Qulbutoké");
        MESSAGE("Qulbutoké est pris dans une toile gluante !");
        MESSAGE("Des pierres pointues transpercent Qulbutoké !");
        MESSAGE("Qulbutoké est blessé par les picots !");
        MESSAGE("Qulbutoké est empoisonné !");
        MESSAGE("2 envoie Okéoké !");
        NONE_OF {
            MESSAGE("Okéoké ennemi est pris dans une toile gluante !");
            MESSAGE("Des pierres pointues transpercent Okéoké ennemi !");
            MESSAGE("Okéoké ennemi est blessé par les picots !");
            MESSAGE("Okéoké ennemi est empoisonné !");
        }
    }
}

DOUBLE_BATTLE_TEST("Court Change used by the player swaps Mist, Safeguard, Aurora Veil, Reflect, Light Screen, Tailwind")
{
    GIVEN {
        WITH_CONFIG(B_TAILWIND_TURNS, GEN_5);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SNOWSCAPE); MOVE(opponentLeft, MOVE_MIST); MOVE(opponentRight, MOVE_SAFEGUARD); }
        TURN { MOVE(opponentLeft, MOVE_AURORA_VEIL); MOVE(opponentRight, MOVE_REFLECT); }
        TURN { MOVE(opponentLeft, MOVE_LIGHT_SCREEN); MOVE(opponentRight, MOVE_TAILWIND); }
        TURN { MOVE(playerLeft, MOVE_COURT_CHANGE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Okéoké utilise Chute de Neige !");
        MESSAGE("Qulbutoké ennemi utilise Brume !");
        MESSAGE("Qulbutoké ennemi utilise Rune Protect !");
        MESSAGE("Qulbutoké ennemi utilise Voile Aurore !");
        MESSAGE("Qulbutoké ennemi utilise Protection !");
        MESSAGE("Qulbutoké ennemi utilise Mur Lumière !");
        MESSAGE("Qulbutoké ennemi utilise Vent Arrière !");
        MESSAGE("Okéoké utilise Change-Côté !");
        MESSAGE("Okéoké échange les effets actifs des deux côtés du terrain !");
        // The effects now end for the player side.
        MESSAGE("Votre équipe n'est plus protégée par le voile mystérieux !");
        MESSAGE("L'effet de l'attaque Brume se dissipe pour votre équipe !");
        MESSAGE("L'effet de l'attaque Protection se dissipe pour votre équipe !");
        MESSAGE("Le vent arrière cesse de souffler derrière votre équipe !");
        MESSAGE("L'effet de l'attaque Voile Aurore se dissipe pour votre équipe !");
        MESSAGE("L'effet de l'attaque Mur Lumière se dissipe pour votre équipe !");
    }
}

DOUBLE_BATTLE_TEST("Court Change used by the opponent swaps Mist, Safeguard, Aurora Veil, Reflect, Light Screen, Tailwind")
{
    GIVEN {
        WITH_CONFIG(B_TAILWIND_TURNS, GEN_5);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_SNOWSCAPE); MOVE(playerLeft, MOVE_MIST); MOVE(playerRight, MOVE_SAFEGUARD); }
        TURN { MOVE(playerLeft, MOVE_AURORA_VEIL); MOVE(playerRight, MOVE_REFLECT); }
        TURN { MOVE(playerLeft, MOVE_LIGHT_SCREEN); MOVE(playerRight, MOVE_TAILWIND); }
        TURN { MOVE(opponentLeft, MOVE_COURT_CHANGE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("Qulbutoké utilise Brume !");
        MESSAGE("Qulbutoké utilise Rune Protect !");
        MESSAGE("Qulbutoké utilise Voile Aurore !");
        MESSAGE("Qulbutoké utilise Protection !");
        MESSAGE("Qulbutoké utilise Mur Lumière !");
        MESSAGE("Qulbutoké utilise Vent Arrière !");
        MESSAGE("Okéoké ennemi utilise Change-Côté !");
        MESSAGE("Okéoké ennemi échange les effets actifs des deux côtés du terrain !");
        // The effects now end for the player side.
        MESSAGE("La neige s'arrête.");
        MESSAGE("L'équipe adverse n'est plus protégée par le voile mystérieux !");
        MESSAGE("L'effet de l'attaque Brume se dissipe pour l'équipe adverse !");
        MESSAGE("L'effet de l'attaque Protection se dissipe pour l'équipe adverse !");
        MESSAGE("Le vent arrière cesse de souffler derrière l'équipe adverse !");
        MESSAGE("L'effet de l'attaque Voile Aurore se dissipe pour l'équipe adverse !");
        MESSAGE("L'effet de l'attaque Mur Lumière se dissipe pour l'équipe adverse !");
    }
}

DOUBLE_BATTLE_TEST("Court Change used by the player swaps G-Max Steelsurge")
{
    GIVEN {
        PLAYER(SPECIES_COPPERAJAH) { GigantamaxFactor(TRUE); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT) { HP(999); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_IRON_HEAD, target: opponentRight, gimmick: GIMMICK_DYNAMAX); }
        TURN { MOVE(opponentLeft, MOVE_COURT_CHANGE); }
        TURN { SWITCH(opponentLeft, 2); SWITCH(playerLeft, 2); }
    } SCENE {
        MESSAGE("Pachyradjah utilise Percée G-Max !");
        SEND_IN_MESSAGE("Qulbutoké");
        MESSAGE("Les lames d'acier transpercent Qulbutoké !");
        NOT MESSAGE("Les lames d'acier transpercent Okéoké ennemi !");
    }
}

DOUBLE_BATTLE_TEST("Court Change used by the player swaps G-Max Vine Lash, G-Max Wildfire, G-Max Cannonade")
{
    enum Species species;
    enum Move move;
    PARAMETRIZE { species = SPECIES_VENUSAUR;  move = MOVE_VINE_WHIP; }
    PARAMETRIZE { species = SPECIES_CHARIZARD; move = MOVE_EMBER; }
    PARAMETRIZE { species = SPECIES_BLASTOISE; move = MOVE_WATER_GUN; }
    GIVEN {
        PLAYER(species) { GigantamaxFactor(TRUE); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN {
            MOVE(playerLeft, move, target: opponentRight, gimmick: GIMMICK_DYNAMAX);
            MOVE(opponentLeft, MOVE_COURT_CHANGE);
        }
    } SCENE {
        switch (species) {
            case SPECIES_VENUSAUR:
                MESSAGE("Florizarre utilise Fouet G-Max !");
                MESSAGE("Qulbutoké is hurt by G-Max Vine Lash's ferocious beating!");
                break;
            case SPECIES_CHARIZARD:
                MESSAGE("Dracaufeu utilise Fournaise G-Max !");
                MESSAGE("Qulbutoké is burning up within G-Max Wildfire's flames!");
                break;
            case SPECIES_BLASTOISE:
                MESSAGE("Tortank utilise Canonnade G-Max !");
                MESSAGE("Qulbutoké is hurt by G-Max Cannonade's vortex!");
                break;
            default:
                break;
        }
        NONE_OF {
            MESSAGE("Okéoké ennemi is hurt by G-Max Vine Lash's ferocious beating!");
            MESSAGE("Okéoké ennemi is burning up within G-Max Wildfire's flames!");
            MESSAGE("Okéoké ennemi is hurt by G-Max Cannonade's vortex!");
        }
    }
}

AI_SINGLE_BATTLE_TEST("AI uses Court Change")
{
    enum Move move;

    PARAMETRIZE { move = MOVE_HEADBUTT; }
    PARAMETRIZE { move = MOVE_REFLECT; }
    PARAMETRIZE { move = MOVE_LIGHT_SCREEN; }
    PARAMETRIZE { move = MOVE_SAFEGUARD; }
    PARAMETRIZE { move = MOVE_SPIKES; }
    PARAMETRIZE { move = MOVE_STEALTH_ROCK; }
    PARAMETRIZE { move = MOVE_TOXIC_SPIKES; }
    PARAMETRIZE { move = MOVE_TAILWIND; }
    PARAMETRIZE { move = MOVE_STICKY_WEB; }
    PARAMETRIZE { move = MOVE_MIST; }
    PARAMETRIZE { move = MOVE_LUCKY_CHANT; }

    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_ZIGZAGOON) { Moves(move, MOVE_CELEBRATE); }
        PLAYER(SPECIES_ZIGZAGOON) { Moves(move, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZIGZAGOON) { Moves(MOVE_COURT_CHANGE, MOVE_HEADBUTT); }
        OPPONENT(SPECIES_ZIGZAGOON) { Moves(MOVE_COURT_CHANGE, MOVE_HEADBUTT); }
    } WHEN {
        TURN { MOVE(player, move); EXPECT_MOVE(opponent, MOVE_HEADBUTT); }
        if (move == MOVE_HEADBUTT)
            TURN { MOVE(player, MOVE_CELEBRATE); NOT_EXPECT_MOVE(opponent, MOVE_COURT_CHANGE); }
        else
            TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_COURT_CHANGE); }
    }
}
