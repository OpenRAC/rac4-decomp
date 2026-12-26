#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    s32 round;
    u8 pad24[8];
    u8 off;
} State;

typedef struct {
    u8 pad0[0x1C];
    State *state;
} Instance;

typedef struct {
    u8 pad0[0x84];
    s16 index;
    u8 pad86[0x9C - 0x86];
    s32 frames;
    s32 shown;
} Camera;

typedef struct {
    u8 pad0[0x86];
    s16 mode;
} Hero;

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} Progress;

typedef struct {
    Progress rounds[64];
    u8 pad300[4];
} LevelProgress;

typedef struct {
    s32 id;
} Round;

extern Instance *D_L01_00222A90;
extern s32 D_0021F218;
extern s32 current_level;
extern LevelProgress level_progress[];
extern u8 mission_just_first_completed;
extern Round *mission_get_record(s32);

static __inline__ s32 bit_of(s32 value, s32 bit) {
    return (value >> bit) & 1;
}

/* Tells whether a fixed camera may start: it is on, belongs to the running round (or to no round while none runs), and the
 * round's intro was not seen before. Starts its counters if so. */
s32 mission_target_is_allowed(Camera *camera, Hero *hero) {
    Instance *instance = &D_L01_00222A90[camera->index];
    State *state = instance->state;

    if (state->off != 0) {
        return 0;
    }
    if (state->round == -1) {
        if (D_0021F218 != 0) {
            return 0;
        }
    } else {
        Round *round;
        Progress *progress;

        if (D_0021F218 == -1) {
            return 0;
        }
        round = mission_get_record(D_0021F218);
        progress = (Progress *)((u8 *)level_progress + (D_0021F218 * 12 + (current_level - 1) % 20 * 0x304));
        if (bit_of(progress->flags, 2) && mission_just_first_completed == 0) {
            return 0;
        }
        if (state->round != round->id) {
            return 0;
        }
    }
    if (hero->mode == 0x13) {
        return 0;
    }
    camera->frames = 0;
    camera->shown = 0;
    return 1;
}
