/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    vu0_q landing;
    u8 pad30[0x30];
    f32 fade;
    u8 pad64[4];
    s32 sound;
    u8 pad6C[0x184];
    u8 trail[0x10];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
} Moby;

extern vu0_q D_0023EE20;
extern s32 D_00222528;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_0046BDD0(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_004E1978(Moby *, s16);
extern void func_004E1AE8(s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_L01_00558F50(void *, vu0_q, void *);
extern s32 func_L01_0055A550(void *, void *, f32);
extern void func_L11_003FDED0(Moby *, vu0_q *);
extern void func_L11_003FEBC8(Moby *);

/* Flies a falling shot from the sky to the ground: fades by height, bursts on a hit and ends with its trail. */
void func_L11_003FDA08(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q last;

    if (vars->sound != -1 && func_004E1978(moby, vars->sound) == 0) {
        vars->sound = -1;
    }
    if (moby->state < 6) {
        if (vars->sound == -1) {
            vars->sound = func_004E1F90(0, 4, moby);
        }
    } else if (vars->sound != -1) {
        func_004E1AE8(vars->sound);
        vars->sound = -1;
    }
    last = vars->position;
    switch (moby->state) {
    case 1:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (vec_z(vars->position) < 300.0f) {
            vars->fade = 1.0f;
            func_00473A88(moby, 2, -1);
        } else {
            vars->fade = 1.0f - (vec_z(vars->position) - 300.0f) / 100.0f;
        }
        func_L01_00558F50(&D_00222528, moby->position, vars->trail);
        func_L11_003FEBC8(moby);
        break;
    case 2:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (func_00441088(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            func_L11_003FDED0(moby, &vars->position);
            func_00473A88(moby, 6, -1);
        } else if (vu0_lane_z_plain(vars->position) < 200.0f) {
            vars->fade = 0.0f;
            func_00473A88(moby, 3, -1);
        } else {
            vars->fade = 1.0f - (300.0f - vu0_lane_z_plain(vars->position)) / 100.0f;
        }
        func_L01_00558F50(&D_00222528, vars->position, vars->trail);
        func_L11_003FEBC8(moby);
        break;
    case 3:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (func_00441088(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            func_L11_003FDED0(moby, &vars->position);
            func_00473A88(moby, 6, -1);
        } else if (vu0_lane_z_plain(vars->position) < 20.0f) {
            vars->fade = 1.0f - (vu0_lane_z_plain(vars->position) - -80.0f) / 100.0f;
            func_00473A88(moby, 4, -1);
        }
        func_L01_00558F50(&D_00222528, vars->position, vars->trail);
        func_L11_003FEBC8(moby);
        break;
    case 4:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (func_00441088(&last, &vars->position, 4, 0, 0) != 0) {
            vars->position = D_0023EE20;
            func_L11_003FDED0(moby, &vars->position);
            func_00473A88(moby, 6, -1);
        } else if (vec_z(vars->position) < -80.0f) {
            vars->landing = vars->position;
            vars->fade = 1.0f;
            func_00473A88(moby, 5, -1);
        } else {
            vars->fade = 1.0f - (vec_z(vars->position) - -80.0f) / 100.0f;
        }
        func_L01_00558F50(&D_00222528, vars->position, vars->trail);
        func_L11_003FEBC8(moby);
        break;
    case 5:
        vars->position = vu0_add_xyz(vars->position, vars->velocity);
        if (vec_z(vars->position) < -180.0f) {
            vars->fade = 0.0f;
            func_00473A88(moby, 6, -1);
        } else {
            vars->fade = 1.0f - (-80.0f - vec_z(vars->position)) / 100.0f;
        }
        func_L01_00558F50(&D_00222528, vars->position, vars->trail);
        func_L11_003FEBC8(moby);
        break;
    case 6:
        func_L01_00558F50(&D_00222528, vars->position, vars->trail);
        if (func_L01_0055A550(&D_00222528, vars->trail, 0.1f) != 0) {
            func_L11_003FEBC8(moby);
        } else {
            func_0046BDD0(moby);
        }
        break;
    }
}
