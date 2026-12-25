/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    f32 position;
    f32 target;
    f32 speed;
    u8 pad10[8];
    s16 sound;
} Inner_400E20;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Inner_400E20 *fAC;
} Arg_400E20;

void func_L06_00401038(void);
f32 func_L06_004012F8(Arg_400E20 *);
s32 func_005CF0E0(Arg_400E20 *, s32);
s32 func_005CF748(s32, s32, Arg_400E20 *);
void func_005CF2A0(s32);
void func_0053F5E0(f32 *, f32 *, f32, f32, f32, f32);
void func_L06_00401350(Arg_400E20 *, f32);
void func_L06_004013F0(Arg_400E20 *);
void func_0053C1C8(Arg_400E20 *, s32, s32);

/* Moves a value toward the target from func_L06_004012F8 with acceleration, playing a looped
   sound while it differs, and changes state when it reaches the target. */
void func_L06_00400E20(Arg_400E20 *moby) {
    Inner_400E20 *vars;
    if (moby->fAC == NULL) {
        return;
    }
    if (moby->f20 == 0) {
        func_L06_00401038();
    }
    vars = moby->fAC;
    switch (moby->f20) {
        case 1: {
            f32 f0 = func_L06_004012F8(moby);
            vars->target = f0;
            if (vars->position != f0) {
                if (vars->sound != -1 && func_005CF0E0(moby, vars->sound) == 0) {
                    vars->sound = -1;
                }
                if (vars->sound == -1) {
                    vars->sound = func_005CF748(0, 4, moby);
                }
            } else {
                if (vars->sound != -1) {
                    func_005CF2A0(vars->sound);
                    vars->sound = -1;
                }
            }
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(moby, vars->position);
            func_L06_004013F0(moby);
            break;
        }
        case 2:
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(moby, vars->position);
            func_L06_004013F0(moby);
            if (vars->position <= vars->target) {
                func_0053C1C8(moby, 3, -1);
            }
            break;
        case 3:
            func_L06_004013F0(moby);
            break;
        case 4:
            func_0053F5E0(&vars->position, &vars->speed, vars->target, 0.01f, 0.01f, 0.05f);
            func_L06_00401350(moby, vars->position);
            func_L06_004013F0(moby);
            if (vars->position >= vars->target) {
                func_0053C1C8(moby, 5, -1);
            }
            break;
        case 5:
            break;
    }
}
