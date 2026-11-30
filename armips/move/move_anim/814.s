.nds
.thumb

.include "armips/include/animscriptcmd.s"

.create "build/move/move_anim/0_814", 0

// Coaching
// Bulk Up animation

a010_814:
    playsepan 2026, -117
    waitse 2029, -117, 20
    callfunction 6, 1, 0, "NaN", "NaN", "NaN", "NaN", "NaN", "NaN", "NaN", "NaN", "NaN"
    waitstate
    end

.close
