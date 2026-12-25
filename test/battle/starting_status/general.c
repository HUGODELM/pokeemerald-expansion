#include "global.h"
#include "event_data.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("SetStartingStatus messages work as intended")
{
    u16 status = 0;

    PARAMETRIZE { status = STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_MISTY_TERRAIN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_GRASSY_TERRAIN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_PSYCHIC_TERRAIN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_TRICK_ROOM_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_MAGIC_ROOM_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WONDER_ROOM_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_TAILWIND_OPPONENT_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_RAINBOW_OPPONENT_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_SEA_OF_FIRE_OPPONENT_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_SWAMP_OPPONENT_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_SPIKES_OPPONENT_L3; }
    PARAMETRIZE { status = STARTING_STATUS_TOXIC_SPIKES_OPPONENT_L2; }
    PARAMETRIZE { status = STARTING_STATUS_STICKY_WEB_OPPONENT; }
    PARAMETRIZE { status = STARTING_STATUS_STEALTH_ROCK_OPPONENT; }
    PARAMETRIZE { status = STARTING_STATUS_SHARP_STEEL_OPPONENT; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_SUN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_RAIN_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_SANDSTORM_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_HAIL_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_SNOW_TEMPORARY; }
    PARAMETRIZE { status = STARTING_STATUS_WEATHER_FOG_TEMPORARY; }

    SetStartingStatus(status);

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_DEFOG) == EFFECT_DEFOG);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
        TURN { MOVE(player, (status >= STARTING_STATUS_SPIKES_OPPONENT_L3 && status <= STARTING_STATUS_SHARP_STEEL_OPPONENT) ? MOVE_DEFOG : MOVE_CELEBRATE); }
        TURN {}
        TURN {}
    } SCENE {
        // Before first turn
        switch (status)
        {
        case STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY:
            MESSAGE("De l'électricité parcourt le terrain !");
            break;
        case STARTING_STATUS_MISTY_TERRAIN_TEMPORARY:
            MESSAGE("La brume recouvre le terrain !");
            break;
        case STARTING_STATUS_GRASSY_TERRAIN_TEMPORARY:
            MESSAGE("Le terrain est couvert d'herbe !");
            break;
        case STARTING_STATUS_PSYCHIC_TERRAIN_TEMPORARY:
            MESSAGE("Le terrain semble étrange !");
            break;
        case STARTING_STATUS_TRICK_ROOM_TEMPORARY:
            MESSAGE("Les dimensions sont faussées !");
            break;
        case STARTING_STATUS_MAGIC_ROOM_TEMPORARY:
            MESSAGE("Une zone bizarre annule les effets des objets tenus !");
            break;
        case STARTING_STATUS_WONDER_ROOM_TEMPORARY:
            MESSAGE("Une zone bizarre échange la Défense et la Défense Spéciale des Pokémon !");
            break;
        case STARTING_STATUS_TAILWIND_OPPONENT_TEMPORARY:
            MESSAGE("Un vent arrière souffle derrière l'équipe adverse !");
            break;
        case STARTING_STATUS_RAINBOW_OPPONENT_TEMPORARY:
            MESSAGE("Un arc-en-ciel apparaît au-dessus de l'équipe adverse !");
            break;
        case STARTING_STATUS_SEA_OF_FIRE_OPPONENT_TEMPORARY:
            MESSAGE("Une mer de feu entoure l'équipe adverse !");
            break;
        case STARTING_STATUS_SWAMP_OPPONENT_TEMPORARY:
            MESSAGE("Un marécage entoure l'équipe adverse !");
            break;
        case STARTING_STATUS_SPIKES_OPPONENT_L3:
            MESSAGE("Des picots s'éparpillent autour de l'équipe adverse !");
            MESSAGE("Qulbutoké ennemi est blessé par les picots !");
            break;
        case STARTING_STATUS_TOXIC_SPIKES_OPPONENT_L2:
            MESSAGE("Des pics toxiques s'éparpillent autour de l'équipe adverse !");
            MESSAGE("Qulbutoké ennemi est gravement empoisonné !");
            break;
        case STARTING_STATUS_STICKY_WEB_OPPONENT:
            MESSAGE("Une toile gluante s'étend autour de l'équipe adverse !");
            MESSAGE("Qulbutoké ennemi est pris dans une toile gluante !");
            break;
        case STARTING_STATUS_STEALTH_ROCK_OPPONENT:
            MESSAGE("Des pierres pointues lévitent autour de l'équipe adverse !");
            MESSAGE("Des pierres pointues transpercent Qulbutoké ennemi !");
            break;
        case STARTING_STATUS_SHARP_STEEL_OPPONENT:
            MESSAGE("Des lames d'acier lévitent autour de l'équipe adverse !");
            MESSAGE("Les lames d'acier transpercent Qulbutoké ennemi !");
            break;
        case STARTING_STATUS_WEATHER_SUN_TEMPORARY:
            MESSAGE("Le soleil brille !");
            break;
        case STARTING_STATUS_WEATHER_RAIN_TEMPORARY:
            MESSAGE("Il commence à pleuvoir !");
            break;
        case STARTING_STATUS_WEATHER_SANDSTORM_TEMPORARY:
            MESSAGE("Une tempête de sable se prépare !");
            break;
        case STARTING_STATUS_WEATHER_HAIL_TEMPORARY:
            MESSAGE("Il commence à grêler !");
            break;
        case STARTING_STATUS_WEATHER_SNOW_TEMPORARY:
            MESSAGE("Il commence à neiger !");
            break;
        case STARTING_STATUS_WEATHER_FOG_TEMPORARY:
            MESSAGE("Un brouillard épais se lève !");
            break;
        }

        // End turn messages
        switch (status)
        {
        case STARTING_STATUS_SEA_OF_FIRE_OPPONENT_TEMPORARY:
            MESSAGE("Qulbutoké ennemi est blessé par la mer de feu !");
            break;
        case STARTING_STATUS_WEATHER_SUN_TEMPORARY:
            MESSAGE("Le soleil brille fort.");
            break;
        case STARTING_STATUS_WEATHER_RAIN_TEMPORARY:
            MESSAGE("La pluie continue de tomber.");
            break;
        case STARTING_STATUS_WEATHER_SANDSTORM_TEMPORARY:
            MESSAGE("La tempête de sable fait rage.");
            break;
        case STARTING_STATUS_WEATHER_HAIL_TEMPORARY: 
            MESSAGE("La grêle continue de tomber.");
            break;
        case STARTING_STATUS_WEATHER_SNOW_TEMPORARY: 
            MESSAGE("La neige continue de tomber.");
            break;
        case STARTING_STATUS_WEATHER_FOG_TEMPORARY: 
            MESSAGE("Le brouillard est épais…");
            break;
        }

        // Turn 3 Defog
        switch (status)
        {
        case STARTING_STATUS_SPIKES_OPPONENT_L3:
            MESSAGE("Les picots autour de l'équipe adverse disparaissent !");
            break;
        case STARTING_STATUS_TOXIC_SPIKES_OPPONENT_L2:
            MESSAGE("Les pics toxiques autour de l'équipe adverse disparaissent !");
            break;
        case STARTING_STATUS_STICKY_WEB_OPPONENT:
            MESSAGE("La toile gluante autour de l'équipe adverse disparaît !");
            break;
        case STARTING_STATUS_STEALTH_ROCK_OPPONENT:
            MESSAGE("Les pierres pointues autour de l'équipe adverse disparaissent !");
            break;
        case STARTING_STATUS_SHARP_STEEL_OPPONENT:
            MESSAGE("Les lames d'acier autour de l'équipe adverse disparaissent !");
            break;
        }

        // Turn 4 end
        switch (status)
        {
        case STARTING_STATUS_TAILWIND_OPPONENT_TEMPORARY:
            MESSAGE("Le vent arrière cesse de souffler derrière l'équipe adverse !");
            break;
        case STARTING_STATUS_RAINBOW_OPPONENT_TEMPORARY:
            MESSAGE("L'arc-en-ciel disparaît au-dessus de l'équipe adverse !");
            break;
        case STARTING_STATUS_SEA_OF_FIRE_OPPONENT_TEMPORARY:
            MESSAGE("La mer de feu autour de l'équipe adverse disparaît !");
            break;
        case STARTING_STATUS_SWAMP_OPPONENT_TEMPORARY:
            MESSAGE("Le marécage autour de l'équipe adverse disparaît !");
            break;
        }

        // Turn 5 end
        switch (status)
        {
        case STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY:
            MESSAGE("L'électricité disparaît du terrain.");
            break;
        case STARTING_STATUS_TRICK_ROOM_TEMPORARY:
            MESSAGE("Les dimensions redeviennent normales !");
            break;
        case STARTING_STATUS_WONDER_ROOM_TEMPORARY:
            MESSAGE("L'effet de Zone Étrange se dissipe ! La Défense et la Défense Spéciale redeviennent normales !");
            break;
        case STARTING_STATUS_MAGIC_ROOM_TEMPORARY:
            MESSAGE("L'effet de Zone Magique se dissipe ! Les objets tenus fonctionnent à nouveau !");
            break;
        case STARTING_STATUS_WEATHER_SUN_TEMPORARY:
            MESSAGE("Le soleil est redevenu normal.");
            break;
        case STARTING_STATUS_WEATHER_RAIN_TEMPORARY:
            MESSAGE("La pluie s'arrête.");
            break;
        case STARTING_STATUS_WEATHER_SANDSTORM_TEMPORARY:
            MESSAGE("La tempête de sable se calme.");
            break;
        case STARTING_STATUS_WEATHER_HAIL_TEMPORARY: 
            MESSAGE("La grêle s'arrête.");
            break;
        case STARTING_STATUS_WEATHER_SNOW_TEMPORARY: 
            MESSAGE("La neige s'arrête.");
            break;
        case STARTING_STATUS_WEATHER_FOG_TEMPORARY: 
            MESSAGE("Le brouillard se dissipe.");
            break;
        }
    } THEN {
        ResetStartingStatuses();
    }
}
