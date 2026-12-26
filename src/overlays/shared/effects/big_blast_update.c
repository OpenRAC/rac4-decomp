/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 ground_height;
    s16 core_frames;
    s16 life_frames;
    u8 pad20[0x4];
    f32 f24;
    u8 pad28[0xC];
    s16 f34;
    u8 pad36[0xA];
    s32 f40;
    u8 pad44[0x8];
    s32 keep_alive;
    s32 detail_level;
} Blast;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Blast *pvars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad00[0x4];
    s32 f4;
    u8 pad08[0x2];
    u8 fA;
    u8 life_frames;
} SmokeData;

typedef struct {
    u8 pad00[0x9];
    u8 f9;
    s16 fA;
    u8 pad0C[0x14];
    SmokeData extra_record;
} Smoke;

s32 multiplayer_match_mode = 0;
extern s32 coop_campaign_active;
extern void *D_00222AA4[2];
extern void *draw_callbacks[2];
extern vu0_q cameras[];
extern u8 D_002239D0[8];
extern u8 D_00222B50[8];

void platform_carry_point(vu0_q *, vu0_q *, s32);
void blast_fog_flash_update(Blast *);
f32 angle_add(f32, f32);
s32 timer_tick_short(s16 *);
s32 timer_tick(s32 *);
void moby_delete(void *);
void callback_list_append(void *, void (*)(void *), void *);
void big_blast_draw(void *);
s32 rand_int(s32, s32);
void vector_random_speed(vu0_q *, f32, f32);
void particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);
f32 math_atan2(f32, f32);
f32 rand_range_signed(f32, f32);
f32 rand_range(f32, f32);
void particle_spawn_trail_type_77(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
f32 rand_angle(void);
vu0_q vector_from_angles(void *, f32, f32, f32);
vu0_q vector_random_components_in_range(f32, f32);
void big_blast_carry_point(vu0_q *, vu0_q *, vu0_q *, s32);
s32 rand_below(s32);
Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, void *, u32, s32);



static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Per-frame update of the large blast: turns its six angles, counts its timers, queues its draw
   and removes it when done. Early on it throws streaks, then a glow trail and smoke along the
   ground. */
void big_blast_update(Moby *moby) {
    Blast *pvars = moby->pvars;
    vu0_q streak, direction, velocity, place, smoke, step;
    f32 pair[2];
    s32 n, vf15;

    platform_carry_point(&moby->position, &moby->position, 0);
    blast_fog_flash_update(pvars);
    pvars->f0 = angle_add(pvars->f0, 0.05235988f);
    pvars->f4 = angle_add(pvars->f4, 0.0034906585f);
    pvars->f8 = angle_add(pvars->f8, 0.004363323f);
    pvars->fC = angle_add(pvars->fC, -0.004363323f);
    pvars->f10 = angle_add(pvars->f10, 0.006981317f);
    pvars->f14 = angle_add(pvars->f14, -0.006981317f);
    timer_tick_short(&pvars->life_frames);
    timer_tick_short(&pvars->f34);
    timer_tick(&pvars->f40);
    if (timer_tick_short(&pvars->core_frames) != 0) {
        if (pvars->life_frames == 0) {
            if (pvars->keep_alive == 0) moby_delete(moby);
            return;
        }
    }
    if (pvars->detail_level < 4) {
        if (multiplayer_match_mode != 0 || coop_campaign_active != 0) {
            callback_list_append(D_00222AA4, big_blast_draw, moby);
        } else {
            callback_list_append(draw_callbacks, big_blast_draw, moby);
        }
    }

    if (pvars->life_frames >= 0x36) {
        f32 yaw;
        s32 streaks = 20;
        s32 j;
        s32 k;

        switch (pvars->detail_level) {
        case 2:
            streaks = 10;
            break;
        case 3:
            streaks = 5;
            break;
        case 4:
            streaks = 2;
            break;
        }
        for (j = 0; j < streaks; j++) {
            s32 life = rand_int(0x14, 0x28);

            vector_random_speed(&streak, 0.26666668f, 0.53333336f);
            particle_spawn_white_streak(&moby->position, &streak, life, 0.004055556f);
        }
        yaw = yaw_to(moby->position, cameras[0]);
        for (k = 0; k < 2; k++) {
            f32 angle = angle_add(yaw, rand_range_signed(0.0f, 2.268928f));
            f32 speed = rand_range(18.0f, 27.0f) * 0.016666668f;
            f32 lift, size;
            s32 life;

            vu0_sin_cos(angle, pair, vf15);
            direction = vu0_set_xyz(direction, vu0_join(vu0_quad_floats(pair[1] * speed, pair[0] * speed), vu0_pair_const_q(0, 0)));
            lift = rand_range(0.0f, 14.0f) * 0.016666668f;
            direction = vu0_set_z(direction, vu0_float_x(lift));
            size = rand_range(0.8f, 1.2f);
            life = rand_int(0x19, 0x23);
            particle_spawn_trail_type_77(0.04f, size, &moby->position, &direction, 0x1E, 0x3F8080FF, 0x8080FF, life, 0, 2.7f, 2.5f);
        }
    }

    if (pvars->detail_level < 3 && (u16)(pvars->life_frames - 13) < 0x1B) {
        f32 pitch, turn, force;
        vu0_q behind;

        pitch = rand_range(-0.9599311f, -1.3962634f);
        turn = rand_angle();
        force = rand_range(0.0f, 0.5f);
        velocity = vector_from_angles(D_002239D0, force * 0.016666668f, turn, pitch);
        behind = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->fC0, vu0_const_x(0xBEE66666)));
        place = vu0_add_xyz(behind, vector_random_components_in_range(0.0f, 0.25f));
        big_blast_carry_point(&velocity, &velocity, &place, 0);
    }

    {
        f32 limit = ((f32)pvars->life_frames * pvars->f24 * -3.0f + 4.0f) * 1.5f;
        f32 ground = pvars->ground_height;
        f32 height = vu0_lane_z(moby->position) - ground;

        if (0.0f < height && height < limit && pvars->life_frames >= 0x1A) {
            f32 part = height / limit;
            f32 count, reach;
            s32 i;
            vu0_q xy, zw, up, side, base;

            xy = vu0_pair_const_q(0, 0);
            zw = vu0_pair_const_q(0x3F800000, 0x3F800000);
            up = vu0_join(xy, zw);
            n = (s32)((1.0f - part) * 30.0f);
            reach = part * -0.65f + 0.75f;
            if (!(0 < n)) n = 1;
            side = vu0_cross_xyz(up, moby->fC0, up);
            side = vu0_resize_at(&side, limit * reach);
            count = (f32)n;
            base = vu0_set_z(moby->position, vu0_float_x(ground + 0.25f));
            smoke = vu0_add_xyz(base, side);
            step = vu0_sub_xyz(vu0_sub_xyz(base, side), smoke);
            step = vu0_scale_xyz(step, vu0_float_x(1.0f / count));
            switch (*(s32 *)((u8 *)pvars + 0x50)) {
            case 2:
                n = (s32)(count * 0.6f);
                break;
            case 3:
                n = (s32)(count * 0.3f);
                break;
            case 4:
                n = (s32)(count * 0.1f);
                break;
            }
            for (i = 0; i < n; i++) {
                s32 turn = rand_below(0x10);
                f32 size;
                Smoke *puff;

                if (rand_below(2) != 0) turn = -turn;
                size = rand_range(0.2f, 1.5f) * 210000.0f;
                puff = particle_spawn_drifting_smoke(&smoke, 0.3f, 1.0f, 0.9f, size, turn, D_00222B50, 0x7F204080, 1);
                smoke = vu0_add_xyz(smoke, step);
                if (puff != 0) {
                    SmokeData *data;

                    puff->fA = rand_int(8, 0x19);
                    puff->f9 = 0x44;
                    data = &puff->extra_record;
                    data->f4 = 2;
                    data->fA = rand_int(0x50, 0x7F);
                    data->life_frames = puff->fA;
                }
            }
        }
    }
}
