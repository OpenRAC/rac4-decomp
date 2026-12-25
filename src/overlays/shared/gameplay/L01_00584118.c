#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 current_mission;
extern void *func_L01_00584068(s32);
extern s32 chunk_switch(u8, s32);
extern s32 func_L01_006538A8(s32, s32);

/* Makes a mission current: switches to its chunk and requests its world. Returns 1. */
s32 func_L01_00584118(s32 mission) {
    void *record;

    current_mission = mission;
    record = func_L01_00584068(mission);
    chunk_switch(*(u8 *)((char *)record + 0x18), 0);
    func_L01_006538A8(*(s32 *)record, 0);
    return 1;
}
