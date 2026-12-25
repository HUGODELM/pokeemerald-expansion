#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Battle Message: Send-in message depends on foe HP")
{
    u32 hp;

    PARAMETRIZE { hp = 100; }
    PARAMETRIZE { hp = 69; }
    PARAMETRIZE { hp = 39; }
    PARAMETRIZE { hp = 9; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { HP(hp); MaxHP(100); }
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        if (hp > 69)
            MESSAGE("En avant, Okéoké !");
        else if (hp > 39)
            MESSAGE("À toi de jouer, Okéoké !");
        else if (hp > 9)
            MESSAGE("Vas-y, Okéoké !");
        else
            MESSAGE("L'adversaire est affaibli ! C'est le moment, Okéoké !");
    }
}

SINGLE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (Singles)")
{
    GIVEN {
        PLAYER(SPECIES_GASTLY);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GIRAFARIG);
    } WHEN {
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        MESSAGE("Un combat est lancé par 2 !");
        MESSAGE("2 envoie Qulbutoké !");
        MESSAGE("En avant, Fantominus !");
        MESSAGE("2 rappelle Qulbutoké !");
        MESSAGE("2 envoie Girafarig !");
    }
}

AI_SINGLE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (AI Singles)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_GASTLY);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_TACKLE);  }
        OPPONENT(SPECIES_GIRAFARIG) { Moves(MOVE_PSYCHIC); }
    } WHEN {
        TURN { EXPECT_SWITCH(opponent, 1); }
    } SCENE {
        MESSAGE("Un combat est lancé par " AI_TRAINER_NAME " !");
        MESSAGE(AI_TRAINER_NAME " envoie Qulbutoké !");
        MESSAGE("En avant, Fantominus !");
        MESSAGE(AI_TRAINER_NAME " rappelle Qulbutoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Girafarig !");
    }
}

DOUBLE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (Doubles)")
{
    GIVEN {
        PLAYER(SPECIES_GASTLY);
        PLAYER(SPECIES_HAUNTER);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_GIRAFARIG);
        OPPONENT(SPECIES_FARIGIRAF);
    } WHEN {
        TURN {
            SWITCH(opponentLeft, 3);
            SWITCH(opponentRight, 2);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par 2 !");
        MESSAGE("2 envoie Qulbutoké et Okéoké !");
        MESSAGE("En avant, Fantominus et Spectrum !");
        MESSAGE("2 rappelle Qulbutoké !");
        MESSAGE("2 envoie Farigiraf !");
        MESSAGE("2 rappelle Okéoké !");
        MESSAGE("2 envoie Girafarig !");
    }
}

AI_DOUBLE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (AI Doubles)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_GASTLY);
        PLAYER(SPECIES_HAUNTER);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_TACKLE);  }
        OPPONENT(SPECIES_WYNAUT)    { Moves(MOVE_TACKLE);  }
        OPPONENT(SPECIES_GIRAFARIG) { Moves(MOVE_PSYCHIC); }
        OPPONENT(SPECIES_FARIGIRAF) { Moves(MOVE_PSYCHIC); }
    } WHEN {
        TURN {
            EXPECT_SWITCH(opponentLeft, 3);
            EXPECT_SWITCH(opponentRight, 2);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par " AI_TRAINER_NAME " !");
        MESSAGE(AI_TRAINER_NAME " envoie Qulbutoké et Okéoké !");
        MESSAGE("En avant, Fantominus et Spectrum !");
        MESSAGE(AI_TRAINER_NAME " rappelle Qulbutoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Farigiraf !");
        MESSAGE(AI_TRAINER_NAME " rappelle Okéoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Girafarig !");
    }
}

MULTI_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (Multi)")
{
    GIVEN {
        PLAYER(SPECIES_GASTLY);
        PARTNER(SPECIES_HAUNTER);
        PARTNER(SPECIES_GENGAR);
        OPPONENT_A(SPECIES_WOBBUFFET);
        OPPONENT_A(SPECIES_FARIGIRAF);
        OPPONENT_B(SPECIES_WYNAUT);
        OPPONENT_B(SPECIES_GIRAFARIG);
    } WHEN {
        TURN {
            SWITCH(playerRight, 1);
            SWITCH(opponentLeft, 1);
            SWITCH(opponentRight, 1);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par 2 et 4 !");
        MESSAGE("2 envoie Qulbutoké ! 4 envoie Okéoké !");
        MESSAGE("3 envoie Spectrum ! En avant, Fantominus !");
        MESSAGE("2 rappelle Qulbutoké !");
        MESSAGE("2 envoie Farigiraf !");
        MESSAGE("3 rappelle Spectrum !");
        MESSAGE("3 envoie Ectoplasma !");
        MESSAGE("4 rappelle Okéoké !");
        MESSAGE("4 envoie Girafarig !");
    }
}

AI_MULTI_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (AI Multi)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_GASTLY);
        PARTNER(SPECIES_HAUNTER);
        PARTNER(SPECIES_GENGAR);
        OPPONENT_A(SPECIES_WOBBUFFET) { Moves(MOVE_TACKLE);  }
        OPPONENT_A(SPECIES_FARIGIRAF) { Moves(MOVE_PSYCHIC); }
        OPPONENT_B(SPECIES_WYNAUT)    { Moves(MOVE_TACKLE);  }
        OPPONENT_B(SPECIES_GIRAFARIG) { Moves(MOVE_PSYCHIC); }
    } WHEN {
        TURN {
            SWITCH(playerRight, 1);
            EXPECT_SWITCH(opponentLeft, 1);
            EXPECT_SWITCH(opponentRight, 1);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par " AI_TRAINER_NAME " et " AI_TRAINER_2_NAME " !");
        MESSAGE(AI_TRAINER_NAME " envoie Qulbutoké ! " AI_TRAINER_2_NAME " envoie Okéoké !");
        MESSAGE(AI_PARTNER_NAME " envoie Spectrum ! En avant, Fantominus !");
        MESSAGE(AI_TRAINER_NAME " rappelle Qulbutoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Farigiraf !");
        MESSAGE(AI_PARTNER_NAME " rappelle Spectrum !");
        MESSAGE(AI_PARTNER_NAME " envoie Ectoplasma !");
        MESSAGE(AI_TRAINER_2_NAME " rappelle Okéoké !");
        MESSAGE(AI_TRAINER_2_NAME " envoie Girafarig !");
    }
}

TWO_VS_ONE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (2v1)")
{
    GIVEN {
        PLAYER(SPECIES_GASTLY);
        PARTNER(SPECIES_HAUNTER);
        PARTNER(SPECIES_GENGAR);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_GIRAFARIG);
        OPPONENT(SPECIES_FARIGIRAF);
    } WHEN {
        TURN {
            SWITCH(opponentLeft, 3);
            SWITCH(playerRight, 1);
            SWITCH(opponentRight, 2);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par 2 !");
        MESSAGE("2 envoie Qulbutoké et Okéoké !");
        MESSAGE("3 envoie Spectrum ! En avant, Fantominus !");
        MESSAGE("2 rappelle Qulbutoké !");
        MESSAGE("2 envoie Farigiraf !");
        MESSAGE("2 rappelle Okéoké !");
        MESSAGE("2 envoie Girafarig !");
        MESSAGE("3 rappelle Spectrum !");
        MESSAGE("3 envoie Ectoplasma !");
    }
}

AI_TWO_VS_ONE_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (AI 2v1)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_GASTLY);
        PARTNER(SPECIES_HAUNTER);
        PARTNER(SPECIES_GENGAR);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_TACKLE);  }
        OPPONENT(SPECIES_WYNAUT)    { Moves(MOVE_TACKLE);  }
        OPPONENT(SPECIES_GIRAFARIG) { Moves(MOVE_PSYCHIC); }
        OPPONENT(SPECIES_FARIGIRAF) { Moves(MOVE_PSYCHIC); }
    } WHEN {
        TURN {
            EXPECT_SWITCH(opponentLeft, 3);
            SWITCH(playerRight, 1);
            EXPECT_SWITCH(opponentRight, 2);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par " AI_TRAINER_NAME " !");
        MESSAGE(AI_TRAINER_NAME " envoie Qulbutoké et Okéoké !");
        MESSAGE(AI_PARTNER_NAME " envoie Spectrum ! En avant, Fantominus !");
        MESSAGE(AI_TRAINER_NAME " rappelle Qulbutoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Farigiraf !");
        MESSAGE(AI_TRAINER_NAME " rappelle Okéoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Girafarig !");
        MESSAGE(AI_PARTNER_NAME " rappelle Spectrum !");
        MESSAGE(AI_PARTNER_NAME " envoie Ectoplasma !");
    }
}

ONE_VS_TWO_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (1v2)")
{
    GIVEN {
        PLAYER(SPECIES_GASTLY);
        PLAYER(SPECIES_HAUNTER);
        OPPONENT_A(SPECIES_WOBBUFFET);
        OPPONENT_A(SPECIES_FARIGIRAF);
        OPPONENT_B(SPECIES_WYNAUT);
        OPPONENT_B(SPECIES_GIRAFARIG);
    } WHEN {
        TURN {
            SWITCH(opponentLeft, 1);
            SWITCH(opponentRight, 1);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par 2 et 4 !");
        MESSAGE("2 envoie Qulbutoké ! 4 envoie Okéoké !");
        MESSAGE("En avant, Fantominus et Spectrum !");
        MESSAGE("2 rappelle Qulbutoké !");
        MESSAGE("2 envoie Farigiraf !");
        MESSAGE("4 rappelle Okéoké !");
        MESSAGE("4 envoie Girafarig !");
    }
}

AI_ONE_VS_TWO_BATTLE_TEST("Battle Message: STRINGID_INTROMSG, STRINGID_INTROSENDOUT, STRINGID_RETURNMON, and STRINGID_SWITCHINMON (AI 1v2)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_GASTLY);
        PLAYER(SPECIES_HAUNTER);
        OPPONENT_A(SPECIES_WOBBUFFET)   { Moves(MOVE_TACKLE);  }
        OPPONENT_A(SPECIES_FARIGIRAF)   { Moves(MOVE_PSYCHIC); }
        OPPONENT_B(SPECIES_WYNAUT)      { Moves(MOVE_TACKLE);  }
        OPPONENT_B(SPECIES_GIRAFARIG)   { Moves(MOVE_PSYCHIC); }
    } WHEN {
        TURN { 
            EXPECT_SWITCH(opponentLeft, 1);
            EXPECT_SWITCH(opponentRight, 1);
        }
    } SCENE {
        MESSAGE("Un combat est lancé par " AI_TRAINER_NAME " et " AI_TRAINER_2_NAME " !");
        MESSAGE(AI_TRAINER_NAME " envoie Qulbutoké ! " AI_TRAINER_2_NAME " envoie Okéoké !");
        MESSAGE("En avant, Fantominus et Spectrum !");
        MESSAGE(AI_TRAINER_NAME " rappelle Qulbutoké !");
        MESSAGE(AI_TRAINER_NAME " envoie Farigiraf !");
        MESSAGE(AI_TRAINER_2_NAME " rappelle Okéoké !");
        MESSAGE(AI_TRAINER_2_NAME " envoie Girafarig !");
    }
}

TO_DO_BATTLE_TEST("Battle Message: Switch-out message changes based on conditions")
/*{
    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        if (???)
            MESSAGE("Ça suffit, Okéoké ! Reviens !");
        else if (???)
            MESSAGE("Okéoké, reviens !");
        else if (???)
            MESSAGE("OK, Okéoké ! Reviens !");
        else
            MESSAGE("Bien joué, Okéoké ! Reviens !");
    }
}*/
