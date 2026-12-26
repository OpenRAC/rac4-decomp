/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x44];
    s32 handle;
    u8 pad48[0x8];
    u8 f50[0xD0];
    u8 f120[0x10];
} SwayingThrusterVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 started;
    u8 pad21[0x8B];
    SwayingThrusterVars *state;
    u8 padB0[0x40];
    vu0_q rotation;
} SwayingThrusterMoby;

/* First lane of a 4-float scale vector {0.05f, 0.05f, 0.05f, 0}, reached gp-relative. */
f32 swaying_thruster_kick_l07 = 0.05f;

extern void moby_sway_init(SwayingThrusterMoby *, void *, s32, s32, s32, s32, s32, s32, s32, s32, void *);
extern void sound_keep_playing_on_moby(s32 *handle_ptr, s32 owner, s32 param);
extern void moby_sway_update(SwayingThrusterMoby *, void *, s32);
extern void joint_set_turn_between_angles(void *, vu0_q, void *, void *);
extern void exhaust_particles_spawn_behind(SwayingThrusterMoby *);

static inline void vec_copy(vu0_q *dst, vu0_q *src)
{
    *dst = *src;
}

/* Copies moby->fF0 and moby->pos, starts the effect once, restarts the state handle, then passes the xyz movement of
   moby->pos since the copy to `joint_set_turn_between_angles` and calls `exhaust_particles_spawn_behind`. */
void swaying_thruster_update_l07(SwayingThrusterMoby *moby)
{
    SwayingThrusterVars *state = moby->state;
    vu0_q saved_f0;
    vu0_q saved_pos;
    vu0_q moved;
    s32 *handle;
    void *f50;

    if (state != 0) {
        vec_copy(&saved_f0, &moby->rotation);
        handle = &state->handle;
        vec_copy(&saved_pos, &moby->pos);
        f50 = state->f50;
        if (moby->started == 0) {
            moby_sway_init(moby, f50, 0, 0, 0, 0, 0, 0, 0, 0, &swaying_thruster_kick_l07);
            moby->started = 1;
            *handle = -1;
        }
        sound_keep_playing_on_moby(handle, (s32)moby, 0);
        moby_sway_update(moby, f50, 0);
        __asm__("vsub.xyz %0, %1, %2" : "=j"(moved) : "0"(moby->pos), "j"(saved_pos));
        joint_set_turn_between_angles(state->f120, moved, &saved_f0, &moby->rotation);
        exhaust_particles_spawn_behind(moby);
    }
}
