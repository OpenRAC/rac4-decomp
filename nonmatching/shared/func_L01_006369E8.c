/* Not matching yet: BYTES 23/868 (7 words differ) (tools/try_func.py func_L01_006369E8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *info;
    u8 pad28[0x94];
    s16 classId;
    u8 padBE[2];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x2F14];
    s32 id;
} Player;

typedef struct {
    vu0_q normal;
    vu0_q position;
    vu0_q velocity;
    Moby *ignore;
    s32 *passes;
    s32 passCount;
    f32 radius;
    f32 bounce;
    f32 limit;
    u8 pad48[4];
    s32 flags;
    s32 sticks;
    s32 material;
    s32 hasTip;
    f32 tipLength;
} Shot;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern s32 D_0021E824[1];
extern Hit D_00242340;
extern vu0_q D_00242360;
extern vu0_q D_00242370;
extern vu0_q D_00242380;
extern Player *D_003660F8[];
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445488(void);
extern void func_004EA490(Player *, vu0_q *, vu0_q *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

static __inline__ vu0_q scaled(vu0_q v, const Shot *shot) {
    v = vu0_copy(v);
    return vu0_scale_xyz(v, vu0_load_x(shot->bounce));
}

/* Moves a player's shot against the world: 0 for no hit, 1 when it bounces off, 2 when it stays at the place it hit. */
s32 func_L01_006369E8(Shot *shot, s32 player) {
    vu0_q up, end;
    s32 result = 0;
    s32 hit, i;

    func_004EA490(D_003660F8[player], &shot->ignore->position, &up);
    if (shot->hasTip) {
        end = vu0_resize_at(&shot->ignore->axes[2], shot->tipLength);
        end = vu0_add_xyz(shot->position, end);
    } else {
        end = shot->position;
    }
    if (D_0021E824[0] == 1) {
        Player *owner = D_003660F8[player];

        player = -1;
        if (owner != NULL) {
            player = owner->id;
        }
        func_004EE000(player);
    }
    if (func_004420A0(&end, shot->radius, shot->flags, shot->ignore)) {
        hit = 1;
    } else if (func_00441088(&shot->normal, &shot->position, shot->flags, shot->ignore, 0)) {
        hit = 2;
    } else {
        hit = 0;
    }
    if (D_0021E824[0] == 1) {
        func_004EE150();
    }
    shot->ignore = NULL;
    if (hit) {
        shot->material = func_00445488();
        if (D_00242340.moby != NULL) {
            for (i = 0; i < shot->passCount; i++) {
                if (D_00242340.moby->classId == shot->passes[i]) {
                    return 0;
                }
            }
            shot->ignore = D_00242340.moby;
        }
        if (hit == 1) {
            shot->position = D_00242370;
        } else {
            shot->position = D_00242360;
        }
        shot->normal = vu0_scale_xyz(D_00242380, vu0_const_x(0x3A800000));
        shot->normal = unit_of(shot->normal);
        if (vu0_read_x(dot_x(up, shot->normal)) < shot->limit || (shot->ignore != NULL && shot->ignore->info->kind == 5 && shot->sticks)) {
            vu0_q along, back, v;

            shot->velocity = func_004FE0E0(shot->velocity, shot->normal);
            result = 1;
            along = vu0_scale_xyz(shot->normal, vu0_float_x(vu0_read_x(dot_x(shot->velocity, shot->normal))));
            back = vu0_scale_xyz(vu0_copy(along), vu0_load_x(shot->bounce));
            shot->velocity = vu0_add_xyz(vu0_sub_xyz(shot->velocity, along), back);
        } else {
            result = 2;
            shot->position = D_00242360;
        }
    }
    return result;
}
