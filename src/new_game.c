#include "global.h"
#include "clock.h"
#include "new_game.h"
#include "random.h"
#include "clock.h"
#include "pokemon.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "rtc.h"
#include "easy_chat.h"
#include "event_data.h"
#include "main_menu.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/map_groups.h"
#include "constants/gameMode.h"
#include "constants/items.h"
#include "difficulty.h"
#include "follower_npc.h"

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void WarpToPokemonLeague(void);
static void GiveDemoTeam(void);
static void GiveDemoBoxes(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_VERY_FAST;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
}

static void ClearPokedexFlags(void)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
}

static void WarpToTruck(void)
{
    if (IS_FRLG)
        SetWarpDestination(MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), WARP_ID_NONE, 6, 6);
    else
        SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    WarpIntoMap();
}

// Mode démo : départ dans le bâtiment de la Ligue, devant la porte du Conseil 4
static void WarpToPokemonLeague(void)
{
    FlagSet(FLAG_ENTERED_ELITE_FOUR); // gardes déjà écartés : porte libre, sans badge
    SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F), MAP_NUM(MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F), WARP_ID_NONE, 9, 4);
    WarpIntoMap();
}

// Mode démo : équipe fixe, IV au maximum, EV et attaques choisis pour le combat
#define DEMO_IVS { 31, 31, 31, 31, 31, 31 }

static const struct PokemonTemplate sDemoTeam[] =
{
    // EV dans l'ordre : PV, Attaque, Défense, Vitesse, Attaque Spé, Défense Spé
    { .species = SPECIES_INFERNAPE, .level = 100, .heldItem = ITEM_ANCESTORS_SPARK, .nature = NATURE_NAIVE,
      .evs = { 4, 252, 0, 252, 0, 0 },
      .moves = { MOVE_SWORDS_DANCE, MOVE_FLARE_BLITZ, MOVE_DRAGON_PULSE, MOVE_EARTHQUAKE } },
    { .species = SPECIES_MIMIKYU_DISGUISED, .level = 100, .heldItem = ITEM_MIMIKIUM_Z, .nature = NATURE_ADAMANT,
      .evs = { 4, 252, 0, 252, 0, 0 },
      .moves = { MOVE_SWORDS_DANCE, MOVE_PLAY_ROUGH, MOVE_SHADOW_SNEAK, MOVE_SHADOW_CLAW } },
    { .species = SPECIES_ARCANINE, .level = 100, .heldItem = ITEM_ANCESTORS_SPARK, .nature = NATURE_ADAMANT,
      .evs = { 252, 252, 4, 0, 0, 0 },
      .moves = { MOVE_FLARE_BLITZ, MOVE_ZING_ZAP, MOVE_PLAY_ROUGH, MOVE_EXTREME_SPEED } },
    // Pas de méga-gemme : Rayquaza méga-évolue s'il connaît Draco-Ascension
    { .species = SPECIES_RAYQUAZA, .level = 100, .heldItem = ITEM_LIFE_ORB, .nature = NATURE_ADAMANT,
      .isShiny = SHINY_MODE_ALWAYS, .doNotUseDefaultShinyness = TRUE,
      .evs = { 4, 252, 0, 252, 0, 0 },
      .moves = { MOVE_DRAGON_ASCENT, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE } },
    { .species = SPECIES_ROARING_MOON, .level = 100, .heldItem = ITEM_BOOSTER_ENERGY, .nature = NATURE_JOLLY,
      .evs = { 4, 252, 0, 252, 0, 0 },
      .moves = { MOVE_KNOCK_OFF, MOVE_ACROBATICS, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE } },
    // En combat, l'épée donne la forme Épée Suprême et change Tête de Fer en Gladius Maximus
    { .species = SPECIES_ZACIAN_HERO, .level = 100, .heldItem = ITEM_RUSTED_SWORD, .nature = NATURE_JOLLY,
      .evs = { 4, 252, 0, 252, 0, 0 },
      .moves = { MOVE_IRON_HEAD, MOVE_PLAY_ROUGH, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE } },
};

static void GiveDemoTeam(void)
{
    struct Pokemon mon;
    struct PokemonTemplate monTemplate;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDemoTeam); i++)
    {
        monTemplate = sDemoTeam[i];                 // copie modifiable de la ligne du tableau
        monTemplate.gender = MON_GENDER_RANDOM;     // 0 voudrait dire « mâle » : on laisse le hasard
        monTemplate.origin = GIFTMON_ORIGIN;        // obligatoire : « Pokémon reçu en cadeau »
        memcpy(monTemplate.ivs, (u16[])DEMO_IVS, sizeof(monTemplate.ivs));
        CreateMonFromTemplate(&mon, &monTemplate);
        GiveScriptedMonToPlayer(&mon, PARTY_SIZE);  // PARTY_SIZE = « première place libre »
    }
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY); // démo : argent au maximum (remplace les 3000 de départ)
    AddBagItem(ITEM_MEGA_RING, 1);      // débloque la méga-évolution
    AddBagItem(ITEM_Z_POWER_RING, 1);   // débloque les capacités Z
    AddBagItem(ITEM_MAX_REVIVE, 99);    // Rappel Max : ranime avec tous les PV
    AddBagItem(ITEM_FULL_RESTORE, 99);  // Guérison : tous les PV et le statut
    AddBagItem(ITEM_FULL_HEAL, 99);     // Total Soin : le statut
    AddBagItem(ITEM_MAX_ELIXIR, 99);    // Élixir Max : tous les PP de toutes les attaques
    FlagSet(FLAG_SYS_POKEMON_GET);      // affiche « POKéMON » dans le menu Start
    FlagSet(FLAG_SYS_POKENAV_GET);      // affiche « POKéNAV » dans le menu Start (carte de Hoenn)
    FlagSet(FLAG_RECEIVED_POKENAV);     // comme si M. Rochard l'avait déjà donné (Devon SARL)
    FlagSet(FLAG_SYS_B_DASH);           // Chaussures de Sport : courir en maintenant B

    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        FlagSet(i);  
}

// Mode démo : boîtes du PC, tous les Pokémon au même niveau
#define DEMO_BOX_LEVEL 100

#include "data/demo_boxes.h"

// À partir de cette Vitesse de base, un attaquant mise sur la Vitesse plutôt que sur les PV
#define DEMO_FAST_BASE_SPEED 80

// Mode démo : 252 EV dans deux statistiques et 4 dans une troisième, selon la nature du Pokémon
static void SetDemoBoxMonEvs(struct PokemonTemplate *monTemplate)
{
    const struct SpeciesInfo *species = &gSpeciesInfo[monTemplate->species];
    const struct NatureInfo *nature = &gNaturesInfo[monTemplate->nature];
    enum Stat first = nature->statUp;
    enum Stat second = STAT_HP;

    if (first == STAT_SPEED)
    {
        // Nature rapide : l'attaque que la nature ne baisse pas, sinon la plus haute
        if (nature->statDown == STAT_ATK)
            second = STAT_SPATK;
        else if (nature->statDown == STAT_SPATK || species->baseAttack >= species->baseSpAttack)
            second = STAT_ATK;
        else
            second = STAT_SPATK;
    }
    else if ((first == STAT_ATK || first == STAT_SPATK)
          && nature->statDown != STAT_SPEED
          && species->baseSpeed >= DEMO_FAST_BASE_SPEED)
    {
        second = STAT_SPEED;
    }

    monTemplate->evs[first] = 252;
    monTemplate->evs[second] = 252;
    if (second != STAT_HP)
        monTemplate->evs[STAT_HP] = 4;
    else if (first != STAT_DEF)
        monTemplate->evs[STAT_DEF] = 4;
    else
        monTemplate->evs[STAT_SPDEF] = 4;
}

static void GiveDemoBoxes(void)
{
    struct Pokemon mon;
    u32 boxId, i, slot;

    for (boxId = 0; boxId < ARRAY_COUNT(sDemoBoxes); boxId++)
    {
        const struct DemoBox *box = &sDemoBoxes[boxId];

        StringCopy(GetBoxNamePtr(boxId), box->name);
        for (i = 0; i < box->count; i++)
        {
            const struct DemoBoxMon *boxMon = &box->mons[i];
            struct PokemonTemplate monTemplate =
            {
                .species = boxMon->species,
                .heldItem = boxMon->heldItem,
                .level = DEMO_BOX_LEVEL,
                .gender = MON_GENDER_RANDOM,
                .nature = boxMon->nature,
                .ivs = DEMO_IVS,
                .origin = GIFTMON_ORIGIN,
                .doNotUseDefaultAbility = TRUE,
            };

            // Le jeu enregistre la place du talent (0 à 2), pas le talent lui-même : on la cherche
            for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
            {
                if (gSpeciesInfo[boxMon->species].abilities[slot] == boxMon->ability)
                {
                    monTemplate.abilityNum = slot;
                    break;
                }
            }
            memcpy(monTemplate.moves, boxMon->moves, sizeof(monTemplate.moves));
            SetDemoBoxMonEvs(&monTemplate);
            CreateMonFromTemplate(&mon, &monTemplate); // donne aussi la forme liée à l'objet tenu
            SetBoxMonAt(boxId, i, &mon.box);
            HandleSetPokedexFlagFromMon(&mon, FLAG_SET_SEEN);
            HandleSetPokedexFlagFromMon(&mon, FLAG_SET_CAUGHT);
        }
    }

    for (i = 0; i < ARRAY_COUNT(sDemoBagItems); i++)
        AddBagItem(sDemoBagItems[i].itemId, sDemoBagItems[i].quantity);
    for (i = 0; i < ARRAY_COUNT(sDemoPCItems); i++)
        AddPCItem(sDemoPCItems[i].itemId, sDemoPCItems[i].quantity);
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

void NewGameInitData(void)
{
#if IS_FRLG
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
#endif
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

#if IS_FRLG
    StringCopy(rivalName, gSaveBlock1Ptr->rivalName);
#endif
    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    gSaveBlock2Ptr->gcnLinkFlags = 0;
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    VarSet(VAR_GAME_MODE, gNewGameMode); // Mémorise le mode choisi (après l'effacement des variables)
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    SetMoney(&gSaveBlock1Ptr->money, 3000);
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    ClearBag();
    NewGameInitPCItems();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    UpdateDailySeed();
    if (VarGet(VAR_GAME_MODE) == GAME_MODE_DEMO)
        WarpToPokemonLeague();
    else
        WarpToTruck();
    if (IS_FRLG)
        RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    else
        RunScriptImmediately(EventScript_ResetAllMapFlags);
#if IS_FRLG
        StringCopy(gSaveBlock1Ptr->rivalName, rivalName);
#endif
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();
    if (VarGet(VAR_GAME_MODE) == GAME_MODE_DEMO)
    {
        GiveDemoTeam();
        GiveDemoBoxes();
    }
}

static void ResetMiniGamesRecords(void)
{
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}
