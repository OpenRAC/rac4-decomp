/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    f32 size;
    s16 frames_left;
    u8 pad12[0x14 - 0x12];
    s16 timer;
    u8 pad16[0x2C - 0x16];
    s32 puffs;
    s16 sparks;
    s16 streaks;
    u8 pad34[0x38 - 0x34];
    s32 parent;
    u8 pad3C[0x58 - 0x3C];
    u32 color;
} Burst;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Burst *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x4];
    s32 f4;
    u8 pad08[0x2];
    u8 fA;
    u8 life_frames;
    u8 pad0C[0x4];
    vu0_q f10;
} SmokeData;

typedef struct {
    u8 pad00[0x9];
    u8 kind;
    s16 life;
    u8 pad0C[0x14];
    SmokeData data;
} Smoke;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

extern View cameras[];
extern s32 current_view;
/* The offset that was used last. */
struct { s32 next; } burst_offset_cursor = { 0 };
extern f32 D_003A4CA0[44];
extern s32 D_00223AD0[2];
extern s32 draw_callbacks[2];

extern void platform_move_pose(Moby *, s32, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern void platform_get_point_delta(Moby *, s32, vu0_q *, vu0_q *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void *particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void explosion_flash_draw(Moby *);
extern void moby_delete_pal(Moby *);

static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The next of 44 stored offsets, which are used in turn. */
static __inline__ f32 next_offset(void) {
    burst_offset_cursor.next = (burst_offset_cursor.next + 1) % 44;
    return D_003A4CA0[burst_offset_cursor.next];
}

/* Every frame of an explosion's particles: follows its parent, and throws streaks or puffs of smoke, by the frames it has
 * left. Removes the moby when its time is over. */
void explosion_particles_update(Moby *moby) {
    Burst *burst = moby->vars;
    Vector offset; Vector streak; Vector place; Vector drift, velocity; vu0_q jitter;
    f32 yaw;

    /* velocity is what the sparks of the US version use. Nothing sets it here, but it still has its 16 bytes of the frame. */
    if (burst->parent != 0) {
        platform_move_pose(moby, burst->parent, moby->position, &moby->fF0, &moby->position, &moby->fF0);
    }
    if (timer_tick_short(&burst->frames_left) == 0) {
        yaw = yaw_to(moby->position, cameras[current_view].position);
        offset.q = 0;
        if (burst->parent != 0) platform_get_point_delta(moby, burst->parent, &moby->position, &offset.q);
        if (burst->frames_left == 48) {
            s32 i;

            for (i = 0; i < burst->streaks; i++) {
                vector_random_speed_pal(&streak.q, burst->size * 0.3f, burst->size * 0.40000004f);
                streak.q = vu0_add_xyz(streak.q, offset.q);
                particle_spawn_white_streak(&moby->position, &streak.q, (rand_int_pal(25, 40) * 5 + 2) / 6, 0.00584000023f);
            }
        } else if (burst->frames_left == 47) {
            s32 turn = 1;
            s32 i;

            for (i = 0; i < burst->puffs; i++) {
                f32 speed, pitch, fade;
                Smoke *puff;

                turn = -turn;
                jitter = vu0_set_x(jitter, vu0_float_x(next_offset() * burst->size));
                jitter = vu0_set_y(jitter, vu0_float_x(next_offset() * burst->size));
                jitter = vu0_set_z(jitter, vu0_float_x(next_offset() * burst->size));
                place.q = vu0_add_xyz(moby->position, jitter);
                speed = rand_range_pal(0.0200000014f, 0.0400000028f) * burst->size;
                pitch = rand_range_signed_pal(0.0f, 1.3962634f);
                drift.q = vector_from_angles_pal(D_00223AD0, speed, angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.5707964f)), pitch);
                drift.q = vu0_add_xyz(drift.q, offset.q);
                puff = particle_spawn_drifting_smoke(&place.q, 0.0f, 1.0f, 1.01f, burst->size * 1.5f * 210000.0f, turn, &drift.q, burst->color, 0);
                if (puff != 0) {
                    SmokeData *data;

                    puff->life = (rand_int_pal(40, 70) * 5 + 2) / 6;
                    data = &puff->data;
                    puff->kind = 0x44;
                    data->f4 = 3;
                    fade = (rand_int_pal(1, 10) * 5 + 2) / 6; puff->data.f10 = vu0_set_w(puff->data.f10, vu0_w_float(fade));
                    data->fA = 0x40;
                    data->life_frames = puff->life;
                }
            }
        } else if (burst->frames_left == 46) {
            /* Empty on the PAL disc, where the US version throws its sparks: the address of vars->timer is still made on the way past this test. */
        }
        timer_tick_short(&burst->timer);
        callback_list_append_pal(draw_callbacks, explosion_flash_draw, moby);
    } else {
        moby_delete_pal(moby);
    }
}
