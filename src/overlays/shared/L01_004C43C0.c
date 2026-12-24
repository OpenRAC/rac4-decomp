/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"

typedef struct {
    u8 pad0[0x320];
    s32 f320;
    s32 f324;
    u8 pad328[0x34];
    f32 f35C;
    u8 pad360[0x12B];
    u8 f48B;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern PalEffectQuad D_00222B50;
extern void func_004729D8(Moby *);
extern void func_004E1F90(s32, s32, Moby *);
extern void func_L01_0056E9D0(s32, Moby *);
extern void func_L01_0056E7F8(Moby *);
extern void func_L01_005A8928(Moby *);
extern void func_L01_00588B08(Moby *);
extern void func_00473A88(Moby *, s32, s32);

/* Bursts in an effect a little above the object, releases what it holds and switches it to state 3. */
s32 func_L01_004C43C0(Moby *moby) {
    Vars *vars = moby->vars;
    PalEffectQuad quad;
    vu0_q position;

    func_004729D8(moby);
    
    func_0041B500(vu0_add_z(moby->position, vu0_load_x(vars->f35C)), 0, 15, 15, 15, 15, 30, 3, 0.4f, 0.0f, 0.0f, 2.0f,
        0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
        D_00222B50);
    func_004E1F90(1, 0, moby);
    if (vars->f324 && vars->f320) {
        func_L01_0056E9D0(vars->f324, moby);
    }
    func_L01_0056E7F8(moby);
    func_L01_005A8928(moby);
    vars->f48B = 0;
    func_L01_00588B08(moby);
    func_00473A88(moby, 3, -1);
    return 0;
}
