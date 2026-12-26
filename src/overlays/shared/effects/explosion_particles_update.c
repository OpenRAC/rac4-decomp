/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
extern f32 burst_offsets[44];
extern s32 D_002239D0[2];
extern s32 draw_callbacks[2];

extern void platform_move_pose(Moby *, s32, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern void platform_get_point_delta(Moby *, s32, vu0_q *, vu0_q *);
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern f32 rand_angle(void);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void explosion_flash_draw(Moby *);
extern void moby_delete(Moby *);

static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The next of 44 stored offsets, which are used in turn. */
static __inline__ f32 next_offset(void) {
    burst_offset_cursor.next = (burst_offset_cursor.next + 1) % 44;
    return burst_offsets[burst_offset_cursor.next];
}

/* Every frame of an explosion's particles: follows its parent, and throws streaks, puffs of smoke or sparks, by the frames
 * it has left. Removes the moby when its time is over. */
void explosion_particles_update(Moby *moby) {
    Burst *burst = moby->vars;
    Vector offset; Vector streak; Vector place; Vector drift, velocity; vu0_q jitter;
    f32 yaw;

    if (burst->parent != 0) {
        platform_move_pose(moby, burst->parent, moby->position, &moby->fF0, &moby->position, &moby->fF0);
    }
    if (timer_tick_short(&burst->frames_left) == 0) {
        yaw = yaw_to(moby->position, cameras[current_view].position);
        offset.q = 0;
        if (burst->parent != 0) platform_get_point_delta(moby, burst->parent, &moby->position, &offset.q);
        if (burst->frames_left == 58) {
            s32 i;

            for (i = 0; i < burst->streaks; i++) {
                vector_random_speed(&streak.q, burst->size * 0.25f, burst->size * 0.33333334f);
                streak.q = vu0_add_xyz(streak.q, offset.q);
                particle_spawn_white_streak(&moby->position, &streak.q, rand_int(25, 40), 0.0040555559f);
            }
        } else if (burst->frames_left == 57) {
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
                speed = rand_range(0.016666668f, 0.033333335f) * burst->size;
                pitch = rand_range_signed(0.0f, 1.3962634f);
                drift.q = vector_from_angles(D_002239D0, speed, angle_add(yaw, rand_range_signed(0.0f, 1.5707964f)), pitch);
                drift.q = vu0_add_xyz(drift.q, offset.q);
                puff = particle_spawn_drifting_smoke(&place.q, 0.0f, 1.0f, 1.01f, burst->size * 1.5f * 210000.0f, turn, &drift.q, burst->color, 0);
                if (puff != 0) {
                    SmokeData *data;

                    puff->life = rand_int(40, 70);
                    data = &puff->data;
                    puff->kind = 0x44;
                    data->f4 = 3;
                    fade = rand_int(1, 10); puff->data.f10 = vu0_set_w(puff->data.f10, vu0_w_float(fade));
                    data->fA = 0x40;
                    data->life_frames = puff->life;
                }
            }
        } else if (burst->frames_left == 56) {
            s32 i;

            for (i = 0; i < burst->sparks; i++) {
                f32 pitch = rand_range(0.43633232f, 0.7853982f);
                f32 turn = rand_angle();

                velocity.q = vector_from_angles(D_002239D0, rand_range(10.0f, 20.0f) * 0.016666668f * burst->size, turn, pitch);
                velocity.q = vu0_add_xyz(velocity.q, offset.q);
                func_00414308(&moby->position, &velocity.q, rand_int(120, 150), 2, 0, 1);
            }
        }
        timer_tick_short(&burst->timer);
        callback_list_append(draw_callbacks, explosion_flash_draw, moby);
    } else {
        moby_delete(moby);
    }
}
