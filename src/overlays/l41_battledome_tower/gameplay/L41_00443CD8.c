/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x20 - 0x14];
    s32 *f20;
    u8 pad24[0x30 - 0x24];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    vu0_q rows[3];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
    f32 f28;
    u8 pad2C[2];
    u8 f2E;
    u8 pad2F;
    s32 f30;
    s32 f34;
} HillState;

typedef struct {
    u8 pad0[0x50];
    HillState f50;
} HillVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    HillVars *fAC;
} HillMoby;

typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
} GameOptions;

extern GameOptions *match_rules;
extern Paths *D_00222698;
extern Cuboid *D_00222820;
extern s32 level_game_time[];
extern s32 func_L41_00443AB8(HillMoby *);
extern s32 func_L41_004438E0(HillMoby *);
extern void func_L41_00443AE0(HillMoby *);
extern void *moby_guber_event_new(void *, s32, s32, s32);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight;

    v = vu0_square(v);
    weight = vu0_sum_xyz(v, vu0_ones());
    __asm__("vsqrt Q, %0x" : : "j"(weight));
    saved[0] = weight;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(v));
    saved[1] = v;
    return v;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Puts an object on a cuboid of its path, notes the size of it, and starts over when its time is up. */
s32 func_L41_00443CD8(HillMoby *moby, s32 event) {
    HillVars *vars = moby->fAC;
    HillState *area = &vars->f50;

    if (event != 0) {
        return 0;
    }
    if (moby->f20 == 1) {
        if (func_L41_00443AB8(moby)) {
            return 0;
        }
        if (match_rules->f2C != 0 || vars->f50.f10 < 0) {
            if (vars->f50.f8 != -1) {
                Path *path = &D_00222698->paths[vars->f50.f8];

                if (path != 0 && path->f12 > 0) {
                    s32 i = func_L41_004438E0(moby);

                    vars->f50.f30 = path->f20[i];
                    vars->f50.f34 |= 1 << i;
                }
            }
        } else {
            vars->f50.f30 = vars->f50.f10;
            vars->f50.f34 = 0;
        }
        if (vars->f50.f30 != -1) {
            Cuboid *box = &D_00222820[vars->f50.f30];

            moby->f10 = *(vu0_q *)&box->f30;
            if (box->f3C == 1.0f) {
                vars->f50.f2E = 1;
            } else {
                vars->f50.f2E = 0;
            }
            vu0_store_x(&vars->f50.f24, length(box->rows[1]));
            vu0_store_x(&vars->f50.f28,
                        length(vu0_rotate_resident(join(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)),
                                    box->rows[0], box->rows[1], box->rows[2])));
            func_L41_00443AE0(moby);
        }
    } else if (moby->f20 == 4) {
        if (match_rules->f2C != 0 && level_game_time[0] - area->f4 > match_rules->f2C * 1000) {
            moby_guber_event_new(moby, 1, 0, 0xFA);
        }
    }
    return 0;
}
