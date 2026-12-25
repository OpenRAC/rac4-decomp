/* Not matching yet: SIZE ours 688 / disc 692 (tools/try_func.py func_L01_003CE0F0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[5];
    s32 f54;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    vu0_q matrix[3];
    u8 pad70[0x10];
} Area;

typedef struct {
    u8 pad0[0x20];
    s32 *list;
    u8 pad24[0xC];
} Set;

typedef struct {
    u8 pad0[0x20];
    Set sets[1];
} Sets;

Moby *D_00220AD0 = 0;
s32 D_00220AD8 = 0;
extern Sets *D_00222818;
extern Area *D_002229A0[];
extern vu0_q D_0022CF00[];
extern s32 D_0038D2B0[];
extern u8 D_0038D4B0[];

/* The first two steps of a lerp whose result is never used: ACC only. */
static __inline__ void lerp_acc_only(vu0_q a, vu0_q t) {
    __asm__("vaddax.xyz ACC, %0, $vf0x" : : "j"(a));
    __asm__("vmsubax.xyz ACC, %0, %1x" : : "j"(a), "j"(t));
}

static __inline__ s32 inside_box(vu0_q v) {
    s32 inside = 0;
    f32 x = vec_x(v);

    if (x < 1.0f && x > -1.0f) {
        f32 y = vec_y(v);

        if (y < 1.0f && y > -1.0f) {
            f32 z = vec_z(v);

            if (z < 1.0f && z > -1.0f) {
                inside = 1;
            }
        }
    }
    return inside;
}

static __inline__ s32 near_edge(vu0_q v) {
    s32 found = 0;
    f32 y = vec_y(v);

    if (y < 1.0f && y > -1.0f) {
        f32 z = vec_z(v);

        if (z < 1.0f && z > -1.0f) {
            found = 1;
        }
    }
    return found;
}

/* Whether the line from the view point to area j passes through another area of the set
 * without the view point lying inside it. */
s32 func_L01_003CE0F0(s32 j) {
    Vars *vars = D_00220AD0->vars;
    Set *set;
    Area *target;
    s32 i;
    s32 count;

    if ((vars->f4E && !D_0038D4B0[j]) || (!vars->f4E && D_0038D4B0[j])) {
        return 1;
    }
    set = &D_00222818->sets[vars->f54];
    target = &D_002229A0[0][set->list[D_0038D2B0[j]]];
    for (i = 0; i < D_00220AD8; i++) {
        Area *area;
        vu0_q view;

        if (i == j) continue;
        area = &D_002229A0[set->list[D_0038D2B0[i]]];
        view = vu0_turn_self(vu0_sub_xyz(D_0022CF00[0], area->pos), area->matrix);
        if (!(inside_box(view) & 0xFF)) {
            vu0_q away = vu0_turn(vu0_sub_xyz(target->pos, area->pos), area->matrix);
            f32 x = vec_x(view);
            f32 end = vec_x(away);

            if (!(0.0f <= x * end)) {
                lerp_acc_only(view, vu0_move_x(x / (end - x)));
                if (near_edge(view) & 0xFF) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
