/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x40];
    u8 remove;
    u8 pad41[0x7];
    f32 drag;
    u8 pad4C[0x8];
    f32 half;
    u8 pad58[0x8];
    f32 damage;
    u8 pad64[0x4];
    s32 time;
    s32 kind;
    u8 pad70[0x10];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x3];
    Model *model;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q forward;
    vu0_q right;
    vu0_q up;
} Moby;

extern void *func_00511CC0(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Moby *func_L01_00447B90(s32, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);
extern void func_L01_00447EC0(Moby *, vu0_q, s32);
extern void func_L01_00448380(Moby *, vu0_q, s32);
extern void func_L01_00441040(Moby *, s32, vu0_q, f32, s32);
extern void func_00474368(Moby *, s32, s32);
extern vu0_q D_00239860[];
extern vu0_q coll_normal[];

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Sends the spent object off backwards, slows it down and picks its next state by its size. */
static __inline__ void launch(Moby *moby) {
    vu0_q back = vu0_const_x(0xBF800000);
    Vars *own = moby->vars;

    func_L01_00447B90(own->kind, moby->pos,
                      vu0_scale_here(vu0_scale_here(own->velocity, vu0_const_x(0x3CA3D70B)), back),
                      own->velocity, moby->scale / moby->model->size * 0.65f,
                      own->damage, own->time, 0x64);
    func_L01_00447EC0(moby, vu0_scale_here(own->velocity, back), 1);
    own->half = moby->scale * 0.5f;
    own->drag = 0.95f;
    if (own->half / moby->model->size < 0.85f) {
        func_00474368(moby, 5, -1);
    } else if (moby->state != 6) {
        func_00474368(moby, 6, -1);
    }
}

/* Sweeps the object along its path, reports a hit, and bounces or removes it. */
void func_L01_00448438__pal(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q half = vu0_const_x(0x3F000000);
    Vector start;
    Vector end;
    s32 hit = 0;

    {
        vu0_q scale = vu0_const_x(0x3C23D70A);
        u32 axes = (u32)&moby->forward;
        vu0_q lead = vu0_add_xyz(vu0_scale_here(vars->velocity, scale), vu0_scale_here(moby->forward, scale));

        start.q = vu0_add_xyz(vu0_add_xyz(moby->pos, lead), vu0_scale_here(((vu0_q *)axes)[2], half));
        end.q = vu0_sub_xyz(vu0_sub_xyz(moby->pos, lead), vu0_scale_here(((vu0_q *)axes)[2], half));
    }
    if (coll_test_line(&start.q, &end.q, 0x80, func_00511CC0(0), 0) != 0) {
        hit = 1;
    } else {
        start.q = vu0_add_xyz(moby->pos, vu0_scale_here(vars->velocity, half));
        end.q = vu0_sub_xyz(moby->pos, vu0_scale_here(vars->velocity, half));
        if (coll_test_line(&start.q, &end.q, 2, func_00511CC0(0), 0) != 0) {
            hit = 1;
            moby->pos = D_00239860[0];
        } else {
            launch(moby);
        }
    }
    if (hit) {
        vu0_q up = coll_normal[0];
        vu0_q n;

        vu0_normalize(&up);
        n = up;
        if (!(0.999f < dot_of(n, moby->up))) {
            func_L01_00447EC0(moby, n, 0);
            func_L01_00448380(moby, n, 0);
            if (moby->state == 8) {
                func_L01_00441040(moby, vars->kind, n, vars->damage, vars->time);
            }
            if (vars->remove != 0) {
                moby->pos = D_00239860[0];
            }
        }
    }
}
