#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x20];
    s32 mission_index;
    u8 pad24[8];
    u8 f2C;
} MissionSpawnRecord;

typedef struct {
    u8 pad00[0x1C];
    MissionSpawnRecord *target;
} Entry;

typedef struct {
    u8 pad00[0x84];
    s16 index;
    u8 pad86[0x9C - 0x86];
    s32 f9C;
    s32 fA0;
} Moby;

typedef struct {
    u8 pad00[0x86];
    s16 kind;
} Other;

typedef struct {
    s32 f0;
    s32 f4;
    u8 flags;
    u8 pad09[3];
} MissionProgress;

typedef struct {
    MissionProgress goals[64];
    s32 flags;
} Row;

extern Entry *level_camera_records;
extern Row level_progress[];
extern s32 current_mission;
extern u8 mission_just_first_completed;
extern s32 current_level;
extern s32 *mission_get_record(s32);

/* Bit n of flags, 0 or 1. */
static __inline__ s32 bit(s32 flags, s32 n) {
    return (flags >> n) & 1;
}

/* Tells whether the owner's target may count for the mission of now and, if so, clears the owner's two counters. A target
   without a mission of its own (-1) counts only in mission 0; any other must be of the mission of now, whose bit 2 is
   clear unless `mission_just_first_completed` is set. */
s32 mission_target_is_allowed(Moby *owner, Other *other)
{
    Entry *entry = level_camera_records + owner->index;
    MissionSpawnRecord *target = entry->target;
    s32 *held;

    if (target->f2C != 0) {
        return 0;
    }
    if (target->mission_index == -1) {
        if (current_mission != 0) {
            return 0;
        }
    } else {
        if (current_mission == -1) {
            return 0;
        }
        held = mission_get_record(current_mission);
        if (bit(level_progress[(current_level - 1) % 20].goals[current_mission].flags, 2) && !mission_just_first_completed) {
            return 0;
        }
        if (target->mission_index != *held) {
            return 0;
        }
    }
    if (other->kind == 0x13) {
        return 0;
    }
    owner->f9C = 0;
    owner->fA0 = 0;
    return 1;
}
