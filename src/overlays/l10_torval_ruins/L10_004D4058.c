/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A;
    s16 x1C;
    u8 pad1E[0x26];
    s32 x44;
} Sub310;

typedef struct {
    f32 x0;
    s32 x4;
    u8 pad8[0x0C];
    s32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
} Sub200;

typedef struct {
    u8 pad0[0x11];
    u8 x11;
} Sub290;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3A0;

typedef struct {
    u8 pad0[0x3F8];
    u8 f3F8;
    u8 f3F9;
    u8 pad3FA[2];
    s32 path;
    u8 pad400[0x30];
    vu0_q goal;
    u8 pad440[4];
    s32 direction;
    u8 pad448[4];
    s32 f44C;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group;
    u8 pad22[0xE];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[2];
    u16 flags;
    u8 pad38[0x2C];
    u8 f64;
    u8 pad65[0x47];
    Vars *vars;
    u8 padB0[0xC];
    s16 cls;
    u8 padBE[0x42];
} Moby;

extern s32 D_0021E694;
extern s32 D_0021E698;
extern u8 D_0039ACD0[];
extern Moby *D_002943C0[];
extern Moby *D_00222914;
s32 D_00222960 = 0;
extern s16 *D_00288D20[];

extern void func_00484098(Moby *);
extern void func_00488870(Moby *, f32, f32, f32, f32);
extern void func_004888E0(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(Moby *, f32, f32, f32);
extern void func_004887D8(Moby *, s32);
extern void func_004844E0(Moby *, void *, s32);
extern void func_L01_005B0B70(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00569EA0(u8 *);
extern s32 rand_below(s32);
extern void func_L10_004D3FA8(Moby *);
extern f32 func_L10_004D46D8(Moby *, vu0_q);
extern void moby_set_state(Moby *, s32, s32);
extern void func_L10_004D44D0(Moby *, s32);

/* Sets up a ship that flies along a path: fills its movement, damage and weapon blocks, places
   its goal on its path, picks a direction of 1 or -1 (or takes a group mate's) and sets its
   first state. */
void func_L10_004D4058(Moby *moby) {
    Vars *vars = moby->vars;
    Sub50 *s50;
    Sub310 *s310;
    Sub200 *s200;
    Sub290 *s290;
    Sub3A0 *s3A0;
    Moby *path;
    s16 *p;
    f32 progress;
    s32 value;

    if (D_0021E694 == 0 && (value = D_0021E698) == 1) {
        moby->f64 = 0;
    }
    value = 0x96;
    moby->f32 = value;
    moby->f30 = 0xFF;
    func_00484098(moby);
    func_00488870(moby, 1.0f, 0.5f, 2.0f, 6.0f);
    func_004888E0(moby, 0.027777778f, 0.027777778f, 0.116666675f, 0.116666675f, 0.06666667f, 0.06666667f, vars->f44C * 0.01f * 0.016666668f);
    func_00488980(moby, 0.029088821f, 0.029088821f, 2.9088824f);
    s50 = (Sub50 *)((u8 *)vars + 0x50);
    s50->x10 = 0.5f;
    s50->x14 = 0.5f;
    *(s32 *)((u8 *)vars + 0x50) |= 0x302;
    func_004887D8(moby, 0);
    func_004844E0(moby, D_0039ACD0, 0);
    s310 = (Sub310 *)((u8 *)vars + 0x310);
    s310->x1C = 0x403;
    s310->x1A = 1;
    s310->x44 = 0;
    s200 = (Sub200 *)((u8 *)vars + 0x200);
    s200->x2C = 8;
    s200->x30 = 20;
    s200->x32 = 0;
    s200->x14 = 0;
    s200->x36 = 0;
    s200->x3C = 1;
    if (s200->x4 < 2) {
        s200->x4 = 20;
        *(f32 *)((u8 *)vars + 0x200) = (f32)*(s32 *)((u8 *)vars + 0x204);
    }
    s290 = (Sub290 *)((u8 *)vars + 0x290);
    func_L01_005B0B70(moby, 5, 3, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    s290->x11 = 1;
    s3A0 = (Sub3A0 *)((u8 *)vars + 0x3A0);
    s3A0->x4 = 1.0f;
    s3A0->x8 |= 4;
    moby->flags |= 0x10;
    func_L01_00569EA0((u8 *)vars + 0x3D8);
    if (!(vars->direction = rand_below(2))) {
        vars->direction = -1;
    }
    path = D_002943C0[vars->path];
    if (path != 0) {
        func_L10_004D3FA8(path);
        progress = func_L10_004D46D8(path, moby->position);
        vars->goal = vu0_set_w(vars->goal, vu0_w_float(progress));
        for (p = D_00288D20[moby->group];
             moby->group != 0xFF && moby->group <= D_00222960 && p != 0 && (p[-1] >= 0 || p == D_00288D20[moby->group]);
             p++) {
            Moby *mate = (Moby *)((s32)D_00222914 + ((*p & 0x7FFF) << 8));

            if (mate == 0) {
                break;
            }
            if (mate->cls == 0x209A && mate->state != 0 && mate != moby && moby->vars->direction != 0) {
                vars->direction = moby->vars->direction;
            }
        }
    }
    if (vars->f3F8 != 0 && vars->f3F9 != 0) {
        moby_set_state(moby, 2, 1);
    } else {
        func_L10_004D44D0(moby, 1);
    }
}
