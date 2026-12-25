/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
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
    vu0_q rows[4];
    vu0_q inverse[4];
} Cuboid;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s16 f2C;
    u8 f2E;
    u8 pad2F;
    s32 f30;
    s32 f34;
    s16 f38[4];
} Area;

typedef struct {
    u8 pad0[0x50];
    Area f50;
} Vars;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
} HillSetupMoby;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Colours;

extern Colours D_00398098;
typedef struct {
    HillSetupMoby *f0;
} Owner;

Owner D_00221960 = { 0 };
typedef struct {
    s32 f0;
} Word;

extern Word current_level;
extern Paths *D_00222698;
extern Cuboid *D_00222820;
extern void matrix3_invert(vu0_q *, vu0_q *);
extern void func_L01_006B3D48(HillSetupMoby *, s32, s32);
extern void moby_set_state(HillSetupMoby *, s32, s32);

static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

static __inline__ vu0_q dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(a, b));

    saved[0] = sum;
    return sum;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ void resize(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

static __inline__ vu0_q upright(void) {
    vu0_q saved[1];
    vu0_q axis = vu0_rotated_axis();

    saved[0] = axis;
    return axis;
}

/* Sets an object up as a round or square area: its size limits, its colour, and the upright cuboids of its path. */
s32 func_L41_004443E8(HillSetupMoby *moby, Vars *vars) {
    Area *area;
    s32 i;
    s32 k;

    moby->f30 = 0xFF;
    moby->f31 = 0;
    moby->f32_ = 0x40;
    moby->f34 |= 1;
    vars->f50.f30 = -1;
    vars->f50.f34 = 0;
    vars->f50.fC = vars->f50.fC > 0x40 ? 0x40 : vars->f50.fC;
    vars->f50.fC = vars->f50.fC < 8 ? 8 : vars->f50.fC;
    for (k = 0; k < 4; k++) {
        vars->f50.f38[k] = -1;
    }
    vars->f50.f18 = vars->f50.f1C = D_00398098.f28 | 0x1F000000;
    vars->f50.f2C = 10;
    if (current_level.f0 == 0x29 || current_level.f0 == 0x3D || current_level.f0 == 0x2F || current_level.f0 == 0x43 ||
        current_level.f0 == 0x30 || current_level.f0 == 0x44 || current_level.f0 == 0x32 || current_level.f0 == 0x46) {
        if (vars->f50.f20 == 4.0f) {
            vars->f50.f20 = 0.5f;
        }
    }
    moby->f98 = 0;
    vars->f50.f14 = 1.0f;
    area = &vars->f50;
    if (D_00221960.f0 == NULL) {
        Path *path = &D_00222698->paths[vars->f50.f8];

        for (i = 0; i < path->f12; i++) {
            Cuboid *box = &D_00222820[path->f20[i]];
            vu0_q zero = vu0_const_x(0);

            box->rows[3] = vu0_add_z_lit(box->rows[3], 1.5f);
            box->rows[0] = vu0_set_z(box->rows[0], zero);
            box->rows[1] = vu0_set_z(box->rows[1], zero);
            if (vu0_read_x(dot(box->rows[2], box->rows[2])) > 1.00001f) {
                box->rows[3] = vu0_set_w(box->rows[3], vu0_w_bits(0x3F800000));
                vars->f50.f24 = sqrt_asm(vu0_read_x(dot_xy(box->rows[0], box->rows[0])) +
                                         vu0_read_x(dot_xy(box->rows[1], box->rows[1])));
                resize(&box->rows[0], vars->f50.f24);
                resize(&box->rows[1], vars->f50.f24);
            } else {
                box->rows[3] = vu0_set_w(box->rows[3], vu0_w_bits(0));
                vu0_store_x(&vars->f50.f24, length(box->rows[1]));
            }
            box->rows[2] = vu0_scale_xyz(upright(), vu0_lit_x(6.0f));
            matrix3_invert(box->inverse, box->rows);
        }
    }
    area->f4 = 0;
    func_L01_006B3D48(moby, -1, 1);
    moby_set_state(moby, 1, -1);
    D_00221960.f0 = moby;
    return 1;
}
