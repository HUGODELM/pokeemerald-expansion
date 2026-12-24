#include "graphics/gimmicks.h"

// Gimmick data

const struct GimmickInfo gGimmicksInfo[GIMMICKS_COUNT] =
{
    [GIMMICK_NONE] = {0},
    [GIMMICK_MEGA] =
    {
        .triggerSheet = &sSpriteSheet_MegaTrigger,
        .triggerPal = &sSpritePalette_MegaTrigger,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .indicatorData = sMegaIndicatorGfx,
        .indicatorPalTag = TAG_MEGA_INDICATOR_PAL,
        .CanActivate = CanMegaEvolve,
        .ActivateGimmick = ActivateMegaEvolution,
        .attackerSlideType = TRAINER_SLIDE_SELF_MEGA_EVOLUTION,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_MEGA_EVOLUTION,
    },
    [GIMMICK_Z_MOVE] =
    {
        .triggerSheet = &sSpriteSheet_ZMoveTrigger,
        .triggerPal = &sSpritePalette_ZMoveTrigger,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .CanActivate = CanUseZMove,
        .ActivateGimmick = ActivateZMove,
        .attackerSlideType = TRAINER_SLIDE_SELF_Z_MOVE,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_Z_MOVE,
    },
    [GIMMICK_ULTRA_BURST] =
    {
        .triggerSheet = &sSpriteSheet_BurstTrigger,
        .triggerPal = &sSpritePalette_BurstTrigger,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .CanActivate = CanUltraBurst,
        .ActivateGimmick = ActivateUltraBurst,
        .attackerSlideType = TRAINER_SLIDE_SELF_MEGA_EVOLUTION,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_MEGA_EVOLUTION,
    },
    [GIMMICK_DYNAMAX] =
    {
        .triggerSheet = &sSpriteSheet_DynamaxTrigger,
        .triggerPal = &sSpritePalette_DynamaxTrigger,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .indicatorData = sDynamaxIndicatorGfx,
        .indicatorPalTag = TAG_MISC_INDICATOR_PAL,
        .CanActivate = CanDynamax,
        .ActivateGimmick = ActivateDynamax,
        .attackerSlideType = TRAINER_SLIDE_SELF_DYNAMAX,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_DYNAMAX,
    },
    [GIMMICK_TERA] =
    {
        .triggerSheet = &sSpriteSheet_TeraTrigger,
        .triggerPal = &sSpritePalette_TeraTrigger,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .indicatorData = NULL, // handled separately
        .indicatorPalTag = TAG_TERA_INDICATOR_PAL,
        .CanActivate = CanTerastallize,
        .ActivateGimmick = ActivateTera,
        .attackerSlideType = TRAINER_SLIDE_SELF_TERA,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_TERA,
    },
    [GIMMICK_ULTIMATE_MOVE] =
    {
        .triggerSheet = NULL, // depends on the species, see gUltimateMovesInfo
        .triggerPal = NULL,
        .triggerTemplate = &sSpriteTemplate_GimmickTrigger,
        .CanActivate = CanUseUltimateMove,
        .ActivateGimmick = ActivateUltimateMove,
        .attackerSlideType = TRAINER_SLIDE_SELF_Z_MOVE,
        .opponentSlideType = TRAINER_SLIDE_OPPONENT_Z_MOVE,
    }
};

// Fakemon: one line per ancestral form. Without a line, the form has no ultimate move button.
const struct UltimateMoveInfo gUltimateMovesInfo[] =
{
    {
        .species = SPECIES_INFERNAPE_ANCESTRAL,
        .move = MOVE_ANCESTRAL_BLAZE,
        .triggerSheet = &sSpriteSheet_AncestralBlazeTrigger,
        .triggerPal = &sSpritePalette_AncestralBlazeTrigger,
        .isCostWorthIt = IsAncestralBlazeCostWorthIt,
    },
    {
        .species = SPECIES_NINETALES_ANCESTRAL,
        .move = MOVE_POLAR_BLAZE,
        .triggerSheet = &sSpriteSheet_PolarBlazeTrigger,
        .triggerPal = &sSpritePalette_PolarBlazeTrigger,
    },
    {
        .species = SPECIES_ARCANINE_ANCESTRAL,
        .move = MOVE_SPARKLING_CHARGE,
        .triggerSheet = &sSpriteSheet_SparklingChargeTrigger,
        .triggerPal = &sSpritePalette_SparklingChargeTrigger,
        .isCostWorthIt = IsSparklingChargeCostWorthIt,
    },
};
