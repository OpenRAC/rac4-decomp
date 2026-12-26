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
extern void sound_stop_handle(s32);
extern void turret_stop_pitch(void *);
extern void joint_set_turn_between_angles(void *, u128, void *, void *);
extern u128 D_L05_00222A50;

/* Takes the height and angle values from the vars, then runs the motor sound and joint updates:
   state 3 or a large change keeps sound type 3 or 4 going, otherwise it stops. */
void turret_update_motion(u8 *arg0) {
    Vec4 local;
    u8 *state;
    Entry *entry;

    local.q = *(u128 *)(arg0 + 0xF0);
    state = *(u8 **)(arg0 + 0xAC);
    *(f32 *)(arg0 + 0xF8) = *(f32 *)(state + 0x2C0);
    *(f32 *)(state + 0x260) = *(f32 *)(state + 0x2E0);
    *(f32 *)(state + 0x1B8) = *(f32 *)(state + 0x2E0);
    *(f32 *)(state + 0x238) = *(f32 *)(state + 0x2E0);
    if (arg0[0x20] != 3) {
        turret_stop_pitch(arg0);
    }
    if (arg0[0x20] == 3) {
        sound_keep_playing_on_moby((s32 *)(state + 0x274), (s32)arg0, 3);
    } else if (fabsf(*(f32 *)(arg0 + 0xF8) - local.f[2]) > 0.001f) {
        sound_keep_playing_on_moby((s32 *)(state + 0x274), (s32)arg0, 4);
    } else {
        entry = sound_from_handle(*(s16 *)(state + 0x274));
        if (entry != 0 && arg0 == entry->f1C && entry->f10 != 0) {
            sound_stop_handle(*(s32 *)(state + 0x274));
            *(s32 *)(state + 0x274) = -1;
        }
    }
    joint_set_turn_between_angles(state + 0x50, D_L05_00222A50, &local, arg0 + 0xF0);
}
