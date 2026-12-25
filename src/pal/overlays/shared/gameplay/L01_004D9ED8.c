/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q f0;
    f32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x2E];
    s32 f60;
    u8 pad64[0x48];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x30];
} Moby;

extern s32 game_frame_count;
extern s32 D_L00_00222390[2];
extern Moby *D_002214F4;
extern vu0_q D_L00_0022CAC0;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046C6B0(Moby *);
extern f32 func_00472F70(void);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L00_005F11F8(Moby *, f32, f32, f32, f32 *, f32 *);
extern s32 func_L01_005981F8(s32, s32, f32);
extern s32 color_pulse(s32, s32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Dot product of two directions. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vec_x(saved[0]);
}

/* Bobs an object and lets its colour pulse with the angle it is seen from; sets off its effect and removes it when it is hit. */
void func_L01_004D9ED8(Moby *moby) {
    Vars *vars = moby->fAC;

    if (moby->f20 == 0) {
        vars->f10 = func_00472F70();
        *(vu0_q *)vars = moby->f10;
        func_00474368(moby, 1, -1);
    }
    if (moby->fBE & 4) {
        if (vars->f1C != -1) {
            D_002214F4[vars->f1C].fBE |= 4;
        }
        func_004E2EF0(0, 0, moby);
        explosion_spawn(moby->f10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0,
                      0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
        func_0046C6B0(moby);
        return;
    }
    if (moby->f31 != 0) {
        f32 angle = ((f32)(game_frame_count % 50) / 50.0f * 2.0f - 1.0f) * 3.1415927f;
        s32 first = color_pulse(0x80202080, 0x20202040, angle);
        s32 second = color_pulse(0x80400000, 0x20000000, angle);
        f32 facing = fabs_asm(dot(unit_of(vu0_sub_xyz(D_L00_0022CAC0, moby->f10)), moby->fC0));

        facing = facing * facing;
        vars->f18 = facing;
        moby->f60 = func_L01_005981F8(second, first, facing);
    }
    func_L00_005F11F8(moby, 0.1f, 0.10471976f, vu0_lane_z(vars->f0), &vars->f10, &vars->f14);
}
