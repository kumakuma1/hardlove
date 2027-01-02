#include "constants/battle_constants.h"
.include "battle_commands.inc"

.data

_000:
    PrintAttackMessage 
    Wait 
    WaitButtonABTime 30
    // But it failed!
    PrintMessage 796, TAG_NONE
    Wait 
    WaitButtonABTime 30
    Call BATTLE_SUBSCRIPT_CRASH_ON_MISS
    Call BATTLE_SUBSCRIPT_HEAVY_RECOIL
    End
