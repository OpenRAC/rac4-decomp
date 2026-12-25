/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad0[0x2E0];
    u8 f2E0;
} Rider;

typedef struct {
    u8 pad0[8];
    Rider *(*f8)(void *);
    u8 padC[0x10];
    f32 (*f1C)(void *);
    u8 pad20[0x20];
    vu0_q *(*f40)(void *);
} Methods;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[2];
    u8 f1E;
    u8 pad1F[0x24];
    u8 f43;
    u8 pad44[8];
    Methods *f4C;
    u8 pad50[0x260];
    u8 f2B0[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Model;

typedef struct {
    u8 pad0[0x10];
    vu0_f4 f10;
    u8 f20;
    u8 pad21[3];
    Model *f24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0x1C];
    void *fB8;
} Moby;

extern void func_L01_004F40C8(Moby *, Vars *);
extern f32 func_004763B0(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_L01_004F2438(Moby *, Vars *);
extern void func_00470FD0(Moby *);
extern void func_L01_004F4428(Moby *, Vars *);
extern void func_L01_004F0368(void *, Moby *, f32);
extern void func_L01_004F1450(Moby *, Vars *);

static __inline__ s32 is_falling(vu0_q *velocity, Vars *vars) {
    Flag falling;

    falling.f = 0;
    if (vec_z(*velocity) < 0.0f) {
        falling.f = vars->f1E == 0;
    }
    return falling.f;
}

/* One step of a hovering vehicle: it falls and slides on its contacts or holds its height, is drawn, and its rider is told whether it hangs free. */
void func_L01_004F49C0(Moby *moby, Vars *vars, s32 move) {
    Methods *methods = vars->f4C;
    Rider *rider = methods->f8(moby->fB8);
    vu0_q *velocity = methods->f40(moby->fB8);
    s32 falling;
    s32 i;

    if (move) {
        if (moby->f20 == 3) {
            *velocity = vu0_sub_z(*velocity, vu0_lit_x(0.008f));
            *velocity = vu0_max_z(*velocity, vu0_lit_x(-1.6000001f));
            falling = is_falling(velocity, vars);
            if (falling) {
                for (i = 0; i < 4; i++) {
                    if (vars->f2B0[i]) {
                        *velocity = vu0_scale_x(*velocity, vu0_lit_x(0.88039887f));
                        *velocity = vu0_scale_y(*velocity, vu0_lit_x(0.88039887f));
                        *velocity = vu0_sub_z(*velocity, vu0_float_x(vec_z(*velocity) * 0.054000005f));
                        break;
                    }
                }
            }
            *(vu0_q *)&moby->f10 = vu0_add_z(*(vu0_q *)&moby->f10, vu0_float_x(vu0_load_f(&((f32 *)velocity)[2])));
        } else {
            f32 step = 0.014400001f;
            f32 height;

            if (vars->f43) {
                *velocity = vu0_scale_x(*velocity, vu0_lit_x(0.76259524f));
                *velocity = vu0_scale_y(*velocity, vu0_lit_x(0.76259524f));
            }
            func_L01_004F40C8(moby, vars);
            height = vars->f14 + vars->f18;
            /* FAKEMATCH: this value is never read. Flow deletes the load, but the empty branch round it stays until jump2 and ends a basic block
             * behind the sum: combine cannot write the sum straight into $f12, and the constants of the call stay behind the addition. */
            if (rider != NULL) {
                falling = rider->f2E0;
            }
            func_004763B0(&moby->f10.z, &((f32 *)velocity)[2], height, step, step, 1.6000001f);
        }
        func_L01_004F2438(moby, vars);
    }
    moby->f98 = moby->f24->f10;
    func_00470FD0(moby);
    moby->f98 = 0;
    func_L01_004F4428(moby, vars);
    func_L01_004F0368(moby->fB8, moby, methods->f1C(moby->fB8));
    func_L01_004F1450(moby, vars);
    if (rider != NULL) {
        rider->f2E0 = 1;
        for (i = 0; i < 4; i++) {
            if (vars->f2B0[i]) {
                rider->f2E0 = 0;
                break;
            }
        }
    }
}
