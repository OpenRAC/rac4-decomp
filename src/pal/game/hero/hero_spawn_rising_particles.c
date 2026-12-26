/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x154];
    f32 x204;
    u8 pad208[0xDC];
    f32 ground;
    u8 pad2E8[0x22DC];
    f32 x25C4;
} Player;

extern u8 D_00222010[8];
extern f32 seconds_per_frame;
extern s32 D_0021E298;

extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Throws ten sparks up around the feet of the player. */
void hero_spawn_rising_particles(Player *player) {
    vu0_q position;
    vu0_q velocity;
    f32 pair[2];
    s32 i;

    for (i = 0; i < 10; i++) {
        s32 life = rand_range_pal(4200.0f, 7350.0f) / 1000.0f;
        s32 size = rand_range_pal(21000.0f, 31500.002f) / 1000.0f;
        f32 speed = rand_range_pal(seconds_per_frame * 0.15f * player->x25C4, seconds_per_frame * 0.7f * player->x25C4);
        f32 angle, tilt, radius;
        s32 vf15;

        position = player->position;
        if (D_0021E298 != 6) {
            position = vu0_set_z(position, vu0_load_x(player->ground));
        }
        angle = rand_angle_pal();
        tilt = rand_range_pal(0.34906584f, 1.3962634f);
        radius = rand_range_pal(0.05f, player->x204 + 0.2f);
        velocity = vector_from_angles_pal(D_00222010, speed, angle, tilt);
        vu0_sin_cos(angle, pair, vf15);
        position = vu0_add_xy(position, pcpyld_asm(0, vu0_quad_xy(pair[1] * radius, pair[0] * radius)));
        particle_spawn_smoke_puff(&position, &velocity, 0x7000C0F0, 0x70F0, 0x21, life, size, 1);
    }
}
