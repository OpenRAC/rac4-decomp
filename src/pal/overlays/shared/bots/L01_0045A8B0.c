/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
    u8 pad24[0x12];
    u16 f36;
    u8 pad38[0xAC - 0x38];
    Vars *vars;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

struct Vars {
    u8 pad000[0xAC];
    Moby *fAC;
    u8 pad0B0[0x482 - 0xB0];
    u8 f482;
    u8 pad483[0x490 - 0x483];
    u8 f490[0x80];
    u8 f510[0xE0];
    Moby *f5F0;
    u8 pad5F4[0x614 - 0x5F4];
    u8 f614;
    u8 pad615[0x61F - 0x615];
    u8 f61F;
    u8 pad620[4];
    u8 f624;
};

extern s32 draw_callbacks;
extern s32 moby_motion_update(Moby *);
extern s64 func_L01_0045D380(void *);
extern void moby_joint_modifier_drive(void *, void *, s32, f32, f32);
extern void func_L01_00598DF8(s32 *, s32, s32);
extern s32 func_00472E40(s32);
extern s32 func_00453D80(u8 *);
extern s32 func_00454480(s32, s32, f32);
extern void func_00470990(Moby *, s32, s32, s32);
extern s32 func_L01_005767F8(void *, void *, s32);
extern void func_L01_0045D658(void *, s32);
extern void func_L01_0045DC40(Moby *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_0047F5F8(Moby *);

/* Updates the bot's two aims, fades it and its gun in with a tint that flickers, and starts its two draws. */
void func_L01_0045A8B0(Moby *moby) {
    Vars *vars;
    s32 amount;

    moby_motion_update(moby);
    if (func_L01_0045D380(moby) != 0) {
        return;
    }
    vars = moby->vars;
    moby_joint_modifier_drive(vars->f5F0, vars->f490, 6, 0.14400001f, 0.8640001f);
    moby_joint_modifier_drive(vars->f5F0, vars->f510, 4, 0.0432f, 0.43200004f);
    if (vars->f61F != 0) {
        s32 color, red, green, blue, alpha;

        amount = vars->f61F;
        func_L01_00598DF8(&amount, 0xFF, 4);
        if ((vars->f61F = *(u8 *)&amount) < 0xFF) {
            vu0_q scale = vu0_float_x((f32)amount / 255.0f);

            moby->fC0 = vu0_scale_xyz(moby->fC0, scale);
            moby->fD0 = vu0_scale_xyz(moby->fD0, scale);
            vars->fAC->fC0 = vu0_scale_xyz(vars->fAC->fC0, scale);
            scale = vu0_float_x((f32)amount / 255.0f);
            vars->fAC->fD0 = vu0_scale_xyz(vars->fAC->fD0, scale);
        }
        if (func_00472E40(8) == 0) {
            vars->f624 = 8;
        } else {
            func_00453D80(&vars->f624);
        }
        color = func_00454480(0x40209010, 0x9020FF10, (f32)vars->f624 / 8.0f);
        red = (color >> 16) & 0xFF;
        green = (color >> 8) & 0xFF;
        blue = color & 0xFF;
        alpha = color >> 24;
        func_00470990(moby, red, green, blue);
        moby->f23 = alpha - (amount >> 3);
        moby->f36 |= 8;
        func_00470990(vars->fAC, red, green, blue);
        vars->fAC->f23 = alpha - (amount >> 3);
        vars->fAC->f36 |= 8;
    }
    if (vars->f482 == 0) {
        func_L01_005767F8(func_L01_0045D658, moby, 0);
    }
    if (vars->f614 != 0) {
        func_00449A28(&draw_callbacks, func_L01_0045DC40, moby);
    }
    if (moby->fBC == 0x246D && vars->f5F0 != 0) {
        func_0047F5F8(moby);
        func_0047F5F8(vars->f5F0);
    }
}
