/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_zero.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q f00;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 f40;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 f4E;
    s8 f4F;
    s32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    s32 f60;
    s32 f64;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x1E];
    s16 f92;
    u8 pad94[0xC];
    u8 *fA0;
    s32 fA4;
} Vars;

extern u8 *func_0046C1F0(s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_L01_0046FF58(u8 *);
extern s32 func_005492C0(void *, s32);
extern void func_0054ADA8(void *, s32, s32);
extern s32 func_L01_0063BD68(u8 *, s32);
extern s32 func_004EB6F0(u8 *, vu0_q *, u8 *, f32, f32, f32);
extern void moby_update_bounds(u8 *);
extern void func_0046C6B0(u8 *);
s32 D_L01_002219C4 = 1600;

u8 *func_L01_00471AA0(u8 *owner, vu0_q *position, vu0_q *velocity, u8 *hero)
{
    u8 *moby = func_0046C1F0(0x24F8, 0xB0);
    Vars *vars;

    if (moby != NULL && hero != NULL) {
        vars = *(Vars **)(moby + 0xAC);
        moby[0x20] = 0;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        func_00474368(moby, 0, -1);
        vars->fA0 = hero;
        *(vu0_q *)(moby + 0x10) = *position;
        vars->f00 = *velocity;
        func_L01_0046FF58(moby);
        func_0054ADA8(moby, 9, func_005492C0(*(void **)(vars->fA0 + 0x26E4), 9));
        if (func_005492C0(*(void **)(vars->fA0 + 0x26E4), 9) >= 0x62) {
            vars->fA4 = 2;
        } else if (func_005492C0(*(void **)(vars->fA0 + 0x26E4), 9) >= 9) {
            vars->fA4 = 1;
        }
        *(s32 *)((u8 *)vars + 0x60) = 30;
        *(s16 *)((u8 *)vars + 0x4C) = 1;
        *(s32 *)((u8 *)vars + 0x64) = 0;
        *(s32 *)((u8 *)vars + 0x50) = 0;
        *(s32 *)((u8 *)vars + 0x44) = 0;
        vars->f92 = 0;
        vars->f10 = vu0_zero_kept();
        vars->f10 = vu0_set_x(vars->f10, vu0_const_x(0x3F800000));
        vars->f30 = vars->f10;
        vars->f20 = vars->f10;
        vars->f58 = 0.031415927f;
        vars->f40 = (D_L01_002219C4 * 5 + 2) / 6;
        *(u8 **)(moby + 0xB8) = owner;
        vars->f48 = func_L01_0063BD68(moby, 0);
        if (vars->f48 != -1) {
            vars->f4F = func_004EB6F0(moby, (vu0_q *)(moby + 0x10), vars->fA0, 1.0f, 1.0f, 1.0f);
            vars->f4E = -1;
            vars->f70 = 0;
            moby_update_bounds(moby);
            return moby;
        }
        func_0046C6B0(moby);
    }
    return NULL;
}
