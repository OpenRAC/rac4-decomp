/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x174];
    s32 slot_mask;
} SpawnWave;

typedef struct {
    u8 pad0[0x10];
    void *encounter;
    SpawnWave *wave;
} PooledMobyVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 is_drawn;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    PooledMobyVars *pvars;
    u8 padB0[0x40];
    vu0_q rotation;
} MobyView;

extern s32 spawn_wave_is_finished(void *);
extern void encounter_wave_spawn_one(void *, void *, vu0_q, vu0_q *, s32, void *);
extern void moby_break_into_pieces(MobyView *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void camera_shake_in_range(s32, vu0_q, s32, f32, f32, f32);
extern void particle_burst_spawn(MobyView *self);

/* Throws the pieces of an object about, from a point. */
static __inline__ void burst(MobyView *self, vu0_q at) {
    moby_break_into_pieces(self, 0xFFFF, at, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
}

/* Bursts the object: drops what it still holds, one per bit of the mask, then hides it with sparks, a shake and particles. */
void pooled_moby_burst(MobyView *self) {
    PooledMobyVars *vars = self->pvars;
    s32 mask = vars->wave->slot_mask;
    s32 i = 0;
    s32 count = 0;

    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    while (!spawn_wave_is_finished(vars->wave) && i < count) {
        vu0_q target = self->position;
        vu0_q turn[1];

        turn[0] = self->rotation;

        encounter_wave_spawn_one(vars->encounter, vars->wave, target, turn, 3, NULL);
        i++;
    }
    burst(self, vu0_zero_r());
    self->mode_flags |= 1;
    self->is_drawn = 0;
    self->collision = 0;
    camera_shake_in_range(0x1E, self->position, 0, 0.5f, 32.0f, 64.0f);
    particle_burst_spawn(self);
}
