/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x6C];
    u8 f7C;
    u8 pad7D[0x7];
    s16 f84;
    s16 f86;
    u8 pad88[0xC];
    s32 f94;
} Camera;

typedef struct {
    u8 pad00[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q f40;
    u8 pad50[0x8];
    f32 f58;
    u8 pad5C[0x94];
    Moby *fF0;
    u8 padF4[0x8];
    s32 fFC;
} Hero;

typedef struct {
    u8 pad00[0x50];
    Camera *f50;
    Camera *f54;
    u8 pad58[0x38];
    vu0_q f90;
    u8 padA0[0xB0];
    Hero f150;
    u8 pad250[0x220];
} Player;

typedef struct {
    u8 pad00[0x20];
    s16 f20[4];
    s16 f28[4];
    s16 f30[4];
    u8 pad38[0x4];
    u8 f3C[4];
} LookVars;

typedef struct {
    u8 pad00[0x1C];
    LookVars *f1C;
} Instance;

typedef struct {
    u16 f0;
    u32 f4;
    u32 f8;
} Usage;

typedef struct {
    u8 pad00[0x9C];
    Usage f9C;
} Records;

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Collider;

extern Player D_00230380[];
s32 camera_look_block_flags[2] = { 0 };
extern Instance *D_L01_00222A90;
extern Records D_001F7750;
extern u32 D_0021DAF0;
extern s32 current_level;

Collider *func_L00_005A0A88(vu0_q, f32);
void func_L00_0058EFF0(s32, vu0_q *, f32, f32);
f32 func_00454170(f32);
void camera_reset(s32, s32);
s32 timer_tick_short(s16 *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The direction of an angle on the ground, w kept. */
static __inline__ void flat_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Decides whether the look camera takes over and returns 1 when it does. While the look is held the camera turns to where the
 * player faces and it takes over after seven frames (at once next to a camera of kind 32); after the release it goes on
 * turning for up to 25 frames, or is reset when it faces 80 degrees or more away from the player. ahead and facing are read
 * before they are set, as on the disc: only their w is left. */
s32 func_L00_00591508(Camera *camera, Camera *active_camera) {
    vu0_q ahead, facing;
    Player *player = &D_00230380[camera->f94];
    s32 *blocked = &camera_look_block_flags[camera->f94];
    LookVars *vars = D_L01_00222A90[camera->f84].f1C;
    Hero *hero = &player->f150;

    if (*blocked != 0) {
        *blocked = 0;
        return 0;
    }
    *blocked = 0;
    if (hero->fFC == camera->f86 || hero->fFC == 0x51) {
        Camera *current = player->f50;

        if ((active_camera->f86 == 0x20 || active_camera->f86 == 0 || active_camera->f86 == 10 || active_camera->f86 == 14 || active_camera->f86 == 2)
            && (active_camera->f86 == 0x20 || current->f86 == 0 || current->f86 == 10 || current->f86 == 14 || current->f86 == 2)) {
            Collider *collider = func_L00_005A0A88(hero->f40, 0.25f);

            if (collider != 0 && (collider->f18 & 1)) {
                return 0;
            }
            vars->f28[camera->f94] = 1;
            vars->f30[camera->f94] = 0;
            vars->f20[camera->f94]++;
            if (vars->f20[camera->f94] >= 6) {
                if ((player->f54 != 0 && player->f54->f86 == 0x20) || current->f86 == 0x20) {
                    vars->f3C[camera->f94] = 1;
                    return 1;
                }
                if (current->f86 == 0) {
                    camera->f7C = 5;
                }
                return 1;
            }
            if ((player->f54 != 0 && player->f54->f86 == 0x20) || current->f86 == 0x20) {
                vars->f3C[camera->f94] = 1;
                return 1;
            }
            flat_direction(&ahead, hero->f58);
            func_L00_0058EFF0(camera->f94, &ahead, 0.06981317f, 0.0f);
        } else {
            vars->f20[camera->f94] = 0;
            vars->f28[camera->f94] = 0;
        }
    } else {
        vars->f20[camera->f94] = 0;
        if (vars->f28[camera->f94] != 0) {
            vars->f28[camera->f94] = 0;
            if (player->f50->f86 == 0) {
                Records *records = &D_001F7750;
                Usage *usage = &records->f9C;
                vu0_q along, to_camera, to_hero;
                f32 size;

                if (usage->f0 < 0xFFFF) {
                    usage->f0++;
                }
                if (D_0021DAF0 > usage->f4) {
                    usage->f4 = D_0021DAF0;
                }
                usage->f8 = usage->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
                along = vu0_scale_xyz(player->f90, vu0_float_x(dot(player->f90, player->f50->f0)));
                to_camera = vu0_sub_xyz(player->f50->f0, along);
                along = vu0_scale_xyz(player->f90, vu0_float_x(dot(player->f90, hero->fF0->fC0)));
                to_hero = vu0_sub_xyz(hero->fF0->fC0, along);
                size = length(to_hero);
                if (size != 0.0f) {
                    size *= length(to_camera);
                }
                if (size != 0.0f) {
                    f32 cosine = dot(to_hero, to_camera) / size;

                    if (1.5707964f - func_00454170(cosine) >= 1.3962634f) {
                        camera_reset(camera->f94, 1);
                        return 0;
                    }
                }
                vars->f30[camera->f94] = 25;
            }
        }
    }
    if (vars->f30[camera->f94] != 0 && player->f50->f86 != 0x20 && (player->f54 == 0 || player->f54->f86 == 0x20)) {
        timer_tick_short(&vars->f30[camera->f94]);
        flat_direction(&facing, hero->f58);
        func_L00_0058EFF0(camera->f94, &facing, 0.13962634f, 0.0f);
    }
    return 0;
}
