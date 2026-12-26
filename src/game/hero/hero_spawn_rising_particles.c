/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

extern f32 seconds_per_frame;
extern s32 current_level;
extern s32 D_00222010[2];
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns ten particles rising at random spots round the hero, at the liquid surface
   height except on level 6. */
void hero_spawn_rising_particles(u8 *hero) {
    struct { f32 sin_cos[2]; u8 pad[8]; vu0_q position, velocity; } v;
    s32 i, size, life;
    f32 speed, angle, elevation, radius, speed_base, scale;
    s32 vf15;
    vu0_q place, step;

    for (i = 9; i >= 0; i--) {
        size = (s32)(rand_range(4200.0f, 7350.0f) / 1000.0f);
        life = (s32)(rand_range(21000.0f, 31500.001953125f) / 1000.0f);
        speed_base = seconds_per_frame;
        scale = *(f32 *)(hero + 0x25C4);
        speed = rand_range(speed_base * 0.15f * scale, speed_base * 0.7f * scale);
        place = *(vu0_q *)(hero + 0xA0);
        v.position = place;
        if (current_level != 6) {
            step = vu0_scalar(*(s32 *)(hero + 0x2E4));
            place = vu0_set_z(place, step);
            v.position = place;
        }
        angle = rand_angle();
        elevation = rand_range(0.34906584f, 1.39626336f);
        radius = rand_range(0.05f, *(f32 *)(hero + 0x204) + 0.2f);
        v.velocity = vector_from_angles(D_00222010, speed, angle, elevation);
        vu0_sin_cos(angle, v.sin_cos, vf15);
        step = vu0_from_quad(pcpyld_asm((vu0_q)0, vu0_xy_mixed(v.sin_cos[1] * radius, v.sin_cos[0] * radius)));
        v.position = vu0_add_xy(v.position, step);
        particle_spawn_smoke_puff(&v.position, &v.velocity, 0x7000C0F0, 0x70F0, 0x28, size, life, 1);
    }
}
