/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -ffast-math -mvu0-use-vf0-vf3 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0056EBC0. */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct { u8 pad0[0x4]; s16 timer; s16 blocked; f32 distance; f32 far_distance; } CameraApproach;
typedef struct { u8 pad0[0x58]; f32 rest_distance; } CameraArm;
typedef struct { vu0_q v0; u8 pad10[0x60]; u8 *follow_data; u8 pad74[0x20]; s32 player_index; } Camera;
typedef struct { u8 pad0[0xC0]; vu0_q vC0; } Src;
typedef struct { u8 pad0[0xF0]; Src *moby; u8 padF4[0xC]; s32 i100; u8 pad104[0x27]; u8 b12B; } Hero;
typedef struct { u8 pad0[0x80]; vu0_q v80; u8 pad90[0x14]; f32 fA4; u8 padA8[0xF0 - 0xA8]; Hero b; u8 pad[0x470 - 0xF0 - sizeof(Hero)]; } E;
extern E player_camera_views_l00[];
extern void camera_follow_override_distance(s32, s32, f32, f32);

static __inline__ s32 facing_away(Camera *a, CameraApproach *q, E *e, Hero *g) {
    vu0_q temp[1];
    s32 hit = 0;

    if ((q->timer != 0 && e->fA4 == 0.0f
         && (temp[0] = vu0_dot_xyz(g->moby->vC0, a->v0), vec_x(temp[0]) <= -0.3f))
        || (__builtin_fabsf(e->fA4) > 0.0001f
            && (temp[0] = vu0_dot_xyz(e->v80, a->v0), vec_x(temp[0]) <= -0.3f))) {
        hit = 1;
    }
    return hit & 0xFF;
}

/* Picks the arm length spring rate and drag for the frame: when the player moves toward the
   camera it raises the wanted distance for 100 frames, otherwise it uses fixed values. */
void camera_arm_length_spring_params(u8 *camera_data, f32 *rate, f32 *drag) {
    Camera *a = (Camera *)camera_data;
    s32 idx = a->player_index;
    CameraApproach *approach = (CameraApproach *)(a->follow_data + 0x260);
    CameraArm *arm = (CameraArm *)(a->follow_data + 0x180);
    E *player = &player_camera_views_l00[idx];
    Hero *hero = &player_camera_views_l00[idx].b;
    f32 amount;

    if (approach->blocked == 0 && facing_away(a, approach, player, hero)) {
        approach->timer = 100;
        amount = player->fA4 * 14.2857f;
        amount = amount < 1.0f ? amount : 1.0f;
        {
            f32 top = hero->b12B == 1 ? 4.0f : approach->far_distance;
            f32 v = arm->rest_distance + (top - arm->rest_distance) * amount;
            if (approach->distance < v) approach->distance = v;
        }
        camera_follow_override_distance(a->player_index, 0, approach->distance, 0.003f);
        *rate = amount * 0.02f + 0.02f;
        *drag = amount * 0.100000009f + 0.2f;
    } else {
        if (approach->timer != 0) {
            approach->timer = 0;
            approach->distance = arm->rest_distance;
        }
        if (hero->i100 == 0x86) {
            *rate = 0.04f;
            *drag = 0.2f;
        } else {
            *rate = 0.02f;
            *drag = 0.2f;
        }
    }
}
