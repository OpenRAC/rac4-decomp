/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    void *f1C;
} Entry;

extern f32 fabsf(f32);
extern void *sound_from_handle(s16);
extern void sound_keep_playing_on_moby(s32 *, s32, s32);
extern s32 sound_is_playing_on_moby(s32, s16);
extern void sound_stop_handle(s32);
extern void vehicle_update_bob(void);
extern void joint_set_turn_between_angles(void *, u128, void *, void *);
extern u128 D_00222C50;

/* Keeps the vehicle's height and related angles in its private data, and starts a sound while
   its vertical offset or the next value is non-zero, stopping it otherwise. */
void vehicle_update_height_sound(u8 *moby) {
    Vec4 local;
    u8 *state;
    Entry *entry;

    local.q = *(u128 *)(moby + 0xF0);
    state = *(u8 **)(moby + 0xAC);
    *(f32 *)(state + 0x240) = local.f[2] - *(f32 *)(state + 0x2B0);
    *(f32 *)(moby + 0xF8) = *(f32 *)(state + 0x2B0);
    *(f32 *)(state + 0x250) = *(f32 *)(state + 0x2D0);
    *(f32 *)(state + 0x1A8) = *(f32 *)(state + 0x2D0);
    *(f32 *)(state + 0x228) = *(f32 *)(state + 0x2D0);
    if (moby[0x20] != 2) {
        vehicle_update_bob();
    }
    if (fabsf(*(f32 *)(state + 0x240)) > 0.0f || fabsf(*(f32 *)(state + 0x244)) > 0.0f) {
        if (*(s32 *)(state + 0x264) == -1 || sound_is_playing_on_moby((s32)moby, *(s16 *)(state + 0x264)) == 0) {
            *(s32 *)(state + 0x264) = -1;
            sound_keep_playing_on_moby((s32 *)(state + 0x264), (s32)moby, 4);
        }
    } else {
        entry = sound_from_handle(*(s16 *)(state + 0x264));
        if (entry != 0 && moby == entry->f1C && entry->f10 != 0) {
            sound_stop_handle(*(s32 *)(state + 0x264));
            *(s32 *)(state + 0x264) = -1;
        }
    }
    joint_set_turn_between_angles(state + 0x50, D_00222C50, &local, moby + 0xF0);
}
