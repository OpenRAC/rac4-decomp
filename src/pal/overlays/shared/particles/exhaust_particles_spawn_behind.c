/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Moby;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The point 0.9 behind the moby's origin, in the moby's own frame. */
static __inline__ vu0_q nozzle(void) {
    return join(vu0_xy_const(0, 0), vu0_z_const(0xBF666666));
}

/* A vector of the given radius in the xy plane. */
static __inline__ vu0_q ring(f32 angle, f32 radius) {
    f32 sc[2];
    s32 vf15;
    u64 zero = vu0_pair_const(0, 0);

    vu0_q lanes = vu0_call_c60(angle, vf15);
    f32 sine, cosine;

    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sine = sc[0];
    cosine = sc[1];
    return vu0_pack(vu0_pair_floats(cosine * radius, sine * radius), zero);
}

/* Spawns six particles behind the object, with small random drifts and colours; probably exhaust. position and
   drift are read before they are set, as on the disc: their w lanes are not written before they are used. */
void exhaust_particles_spawn_behind(Moby *moby) {
    vu0_q position;
    vu0_q drift;
    vu0_q tail;
    vu0_q base;
    vu0_q stretch = vu0_const_x(0x3F19999A);
    s32 i;

    base = vu0_turn_xyz(nozzle(), moby->rows);
    base = vu0_add_xyz(base, moby->position);
    for (i = 0; i < 6; i++) {
        s32 life = (rand_int_pal(1, 1) * 5 + 2) / 6;
        s32 size = (rand_int_pal(5, 10) * 5 + 2) / 6;
        s32 spin = (rand_int_pal(2, 8) * 5 + 2) / 6;
        f32 angle = rand_angle_pal();
        f32 radius = rand_range_pal(0.0f, 0.1f);
        u32 color;
        f32 speed;

        position = vu0_set_xyz(position, ring(angle, radius));
        position = vu0_add_xyz(position, base);
        angle = rand_angle_pal();
        radius = rand_range_pal(0.0f, 0.0f);
        drift = vu0_set_xyz(drift, ring(angle, radius));
        speed = rand_range_pal(0.060000002f, 0.16000001f);
        drift = vu0_set_z(drift, vu0_float_x(-speed));
        speed = rand_range_pal(0.0f, 0.1f) + 0.75f;
        drift = vu0_set_w(drift, vu0_w_float(speed));
        tail = vu0_scale_xyz(drift, stretch);
        speed = rand_range_pal(0.0f, 0.1f) + 0.6f;
        tail = vu0_set_w(tail, vu0_w_float(speed));
        color = color_mix_pal(0x80D0A060, 0x80D08060, rand_range_pal(0.0f, 1.0f));
        particle_spawn_type2(&position, &drift, &tail, color, 0x60606060, life, size, spin, rand_below_pal(6) == 0 ? 0x10017 : 0x17);
    }
}
