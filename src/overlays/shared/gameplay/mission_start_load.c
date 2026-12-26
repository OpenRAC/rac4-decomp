#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 current_mission;
extern void *mission_get_record(s32);
extern s32 chunk_switch(u8, s32);
extern s32 mission_world_request_load(s32, s32);

/* Makes a mission current: switches to its chunk and requests its world. Returns 1. */
s32 mission_start_load(s32 mission) {
    void *record;

    current_mission = mission;
    record = mission_get_record(mission);
    chunk_switch(*(u8 *)((char *)record + 0x18), 0);
    mission_world_request_load(*(s32 *)record, 0);
    return 1;
}
