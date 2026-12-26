#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "pokemon.h"
#include "constants/opponents.h"


// BOFA hard level caps. Each cap is the ace level of the next "cap boss"; it lasts until any one of
// that boss's flags is set (badge flag, or the trainer's defeated flag; the rival has one per
// starter and per Brendan/May). See development_reports/Trainer_Redesign_Plan.md.
#define BEAT(trainer) (TRAINER_FLAGS_START + (trainer))
#define RIVAL(place) {BEAT(TRAINER_BRENDAN_##place##_TREECKO), BEAT(TRAINER_BRENDAN_##place##_TORCHIC), \
                      BEAT(TRAINER_BRENDAN_##place##_MUDKIP), BEAT(TRAINER_MAY_##place##_TREECKO),     \
                      BEAT(TRAINER_MAY_##place##_TORCHIC), BEAT(TRAINER_MAY_##place##_MUDKIP)}

struct LevelCapStep
{
    u16 flags[6];   // the cap ends when any of these is set; unused slots are 0
    u8 cap;
};

static const struct LevelCapStep sLevelCaps[] =
{
    // Split 1 - Norman
    {RIVAL(PETALBURG), 14},           // rival at the south end of Petalburg Coast
    {{FLAG_BADGE01_GET}, 17},
    // Split 2 - Roxanne
    {{BEAT(TRAINER_SIDNEY_ROUTE116)}, 24},
    {{FLAG_BADGE02_GET}, 26},
    // Split 3 - Brawly
    {{BEAT(TRAINER_ARCHIE_WRAITHWOOD)}, 32},   // Archie on the Route 106 beach outside Granite Cave
    {{FLAG_BADGE03_GET}, 35},
    // Split 4 - Wattson
    {RIVAL(ROUTE_110), 41},
    {{BEAT(TRAINER_WALLY_MAUVILLE)}, 44},
    {{FLAG_BADGE04_GET}, 47},
    // Split 5 - Flannery
    // Tabitha has no cap: Mt Chimney is a back-to-back gauntlet that ends with Maxie
    {{BEAT(TRAINER_MAXIE_MT_CHIMNEY)}, 54},
    {{BEAT(TRAINER_GLACIA_FROSTVEIL)}, 56},     // Frostveil Cavern; opens Lavaridge Gym
    {{FLAG_BADGE05_GET}, 58},
    // Split 6 - Winona
    {RIVAL(ROUTE_119), 66},
    {{FLAG_BADGE06_GET}, 70},
    // Split 7 - Tate & Liza
    {RIVAL(LILYCOVE), 73},
    {{BEAT(TRAINER_MAXIE_MAGMA_HIDEOUT)}, 80},
    {{FLAG_BADGE07_GET}, 86},
    // Split 8 - Juan
    {{BEAT(TRAINER_DRAKE_DRAGONTIDE)}, 90},     // Dragontide Isle; opens Juan's gym
    {{FLAG_BADGE08_GET}, 92},            // Juan's gym is open before the Kyogre crisis
    {{BEAT(TRAINER_ARCHIE)}, 96},        // Seafloor Cavern
    // Victory Road and the Elite Four
    {{BEAT(TRAINER_WALLY_VR_1)}, 97},
    {{FLAG_IS_CHAMPION}, MAX_LEVEL},
};

#undef RIVAL
#undef BEAT

static bool32 LevelCapStepCleared(const struct LevelCapStep *step)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(step->flags) && step->flags[i] != 0; i++)
    {
        if (FlagGet(step->flags[i]))
            return TRUE;
    }
    return FALSE;
}

u32 GetCurrentLevelCap(void)
{
    u32 i;

    if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
    {
        for (i = 0; i < ARRAY_COUNT(sLevelCaps); i++)
        {
            if (!LevelCapStepCleared(&sLevelCaps[i]))
                return sLevelCaps[i].cap;
        }
    }
    else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
    {
        return VarGet(B_LEVEL_CAP_VARIABLE);
    }

    return MAX_LEVEL;
}

u32 GetSoftLevelCapExpValue(u32 level, u32 expValue)
{
    static const u32 sExpScalingDown[5] = { 4, 8, 16, 32, 64 };
    static const u32 sExpScalingUp[5]   = { 16, 8, 4, 2, 1 };

    u32 levelDifference;
    u32 currentLevelCap = GetCurrentLevelCap();

    if (B_EXP_CAP_TYPE == EXP_CAP_NONE)
        return expValue;

    if (level < currentLevelCap)
    {
        if (B_LEVEL_CAP_EXP_UP)
        {
            levelDifference = currentLevelCap - level;
            if (levelDifference > ARRAY_COUNT(sExpScalingUp))
                return expValue + (expValue / sExpScalingUp[ARRAY_COUNT(sExpScalingUp) - 1]);
            else
                return expValue + (expValue / sExpScalingUp[levelDifference]);
        }
        else
        {
            return expValue;
        }
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_HARD)
    {
        return 0;
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_SOFT)
    {
        levelDifference = level - currentLevelCap;
        if (levelDifference > ARRAY_COUNT(sExpScalingDown))
            return expValue / sExpScalingDown[ARRAY_COUNT(sExpScalingDown) - 1];
        else
            return expValue / sExpScalingDown[levelDifference];
    }
    else
    {
       return expValue;
    }
}

u32 GetCurrentEVCap(void)
{

    static const u16 sEvCapFlagMap[][2] = {
        // Define EV caps for each milestone
        {FLAG_BADGE01_GET, 30},
        {FLAG_BADGE02_GET, 90},
        {FLAG_BADGE03_GET, 150},
        {FLAG_BADGE04_GET, 210},
        {FLAG_BADGE05_GET, 270},
        {FLAG_BADGE06_GET, 330},
        {FLAG_BADGE07_GET, 390},
        {FLAG_BADGE08_GET, 450},
        {FLAG_IS_CHAMPION, MAX_TOTAL_EVS},
    };

    if (B_EV_CAP_TYPE == EV_CAP_FLAG_LIST)
    {
        for (u32 evCap = 0; evCap < ARRAY_COUNT(sEvCapFlagMap); evCap++)
        {
            if (!FlagGet(sEvCapFlagMap[evCap][0]))
                return sEvCapFlagMap[evCap][1];
        }
    }
    else if (B_EV_CAP_TYPE == EV_CAP_VARIABLE)
    {
        return VarGet(B_EV_CAP_VARIABLE);
    }
    else if (B_EV_CAP_TYPE == EV_CAP_NO_GAIN)
    {
        return 0;
    }

    return MAX_TOTAL_EVS;
}
