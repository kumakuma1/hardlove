#include "constants/battle_constants.h"
.include "battle_commands.inc"

.data

_000:
    PrintAttackMessage 
    Wait 
    WaitButtonABTime 30
    // {0} is protected by the Psychic Terrain!
    PrintMessage 1471, TAG_NICKNAME, BATTLER_CATEGORY_MSG_TEMP
    Wait 
    WaitButtonABTime 30
    Call BATTLE_SUBSCRIPT_CRASH_ON_MISS
    Call BATTLE_SUBSCRIPT_HEAVY_RECOIL
    End 
