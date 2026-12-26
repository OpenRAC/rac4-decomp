/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x80];
    vu0_q fA0;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0xB];
    void *source;
} Sound;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    vu0_q rotation;
} Hero;

extern vu0_q *vehicle_eject_offset_ptr;
extern vu0_q *vehicle_eject_passenger_offset_ptr;
extern void camera_end_scripted_mode(s32, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void hero_teleport(u8 *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);

/* 1 if a hero is in a state. */
static __inline__ s32 is_doing(u8 *hero, s32 state) {
    return *(s32 *)(hero + 0x25CC) == state;
}

/* 1 if a hero rides in its vehicle in the given seat. */
static __inline__ s64 is_riding(u8 *hero, s32 state) {
    s64 r;

    if (*(u8 **)(hero + 0x2EFC) != 0) {
        r = 0;
        if (*(*(u8 **)(hero + 0x2EFC) + 0x27B)) {
            r = is_doing(hero, state);
        }
    } else {
        r = 0;
    }
    return r;
}

/* Stops the sound and the camera of a vehicle and puts its rider down beside it. */
void vehicle_eject_rider(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Sound *sound;
    u8 *hero;

    *(s32 *)(vars + 0x258) = 0;
    sound = sound_from_handle(*(s16 *)(vars + 0x138));
    if (sound != 0 && moby == sound->source && sound->active) {
        sound_stop_handle(*(s32 *)(vars + 0x138));
        *(s32 *)(vars + 0x138) = -1;
    }
    if (*(s32 *)(vars + 0x260) != 0) {
        *(s32 *)(vars + 0x260) = 0;
        camera_set_fov(*(s32 *)(vars + 0x26C), 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    }
    camera_end_scripted_mode(*(s32 *)(vars + 0x26C), 2);
    if (*(u8 **)(vars + 0x130) == 0) {
        *(u8 **)(vars + 0x130) = *(u8 **)(*(u8 **)(vars + 0x268) + 0x2B8);
        if (*(u8 **)(vars + 0x130) == 0) {
            return;
        }
    }
    if (is_riding(*(u8 **)(vars + 0x130), 0x31) & 0xFF) {
        vu0_q place = vu0_turn_point(*vehicle_eject_passenger_offset_ptr, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));

        hero_teleport(*(u8 **)(vars + 0x130), &place, (vu0_q *)(*(u8 **)(vars + 0x130) + 0xB0), -1, 0, 1, 0, 1);
        if (*(u8 **)(*(u8 **)(vars + 0x130) + 0x2DF0) != 0) {
            *(vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x130) + 0x2DF0) + 0x10) = *(vu0_q *)(*(u8 **)(vars + 0x130) + 0xA0);
            *(vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x130) + 0x2DF0) + 0xF0) = *(vu0_q *)(*(u8 **)(vars + 0x130) + 0xB0);
        }
        *(s32 *)(*(u8 **)(*(u8 **)(vars + 0x130) + 0x2EFC) + 0x468) = 0;
    } else if (*(s32 *)(*(u8 **)(vars + 0x130) + 0x25D4) != 0x14) {
        vu0_q place = vu0_turn_point(*vehicle_eject_offset_ptr, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));

        hero = *(u8 **)(vars + 0x130);
        hero_teleport(hero, &place, (vu0_q *)(hero + 0xB0), *(s32 *)(hero + 0x25CC), 0, 1, 0, 1);
        *(s32 *)(*(u8 **)(*(u8 **)(vars + 0x130) + 0x2EFC) + 0x468) = 0;
    }
    *(u8 **)(vars + 0x130) = 0;
}
