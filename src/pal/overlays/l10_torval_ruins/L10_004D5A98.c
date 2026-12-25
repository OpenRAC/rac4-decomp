/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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
    s32 f3FC;
    u8 pad400[0x30];
    vu0_q f430;
    u8 pad440[4];
    s32 f444;
    u8 pad448[4];
    s32 f44C;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 f21;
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

extern s32 D_0021E714;
extern s32 D_0021E718;
extern u8 D_0039AC50[];
extern Moby *D_00294440[];
extern Moby *D_00222994;
s32 D_002229E0 = 0;
extern s16 *D_00288DA0[];

extern void func_00484A60(Moby *);
extern void func_00489328(Moby *, f32, f32, f32, f32);
extern void func_00489398(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00489438(Moby *, f32, f32, f32);
extern void func_00489290(Moby *, s32);
extern void func_00484EB0(Moby *, void *, s32);
extern void func_L01_005B4F98(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056CA60(u8 *);
extern s32 func_00472E40(s32);
extern void func_L10_004D59E8(Moby *);
extern f32 func_L10_004D6118(Moby *, vu0_q);
extern void func_00474368(Moby *, s32, s32);
extern void func_L10_004D5F10(Moby *, s32);

/* Sets up a turret's blocks in its variables, links it to its owner and picks up the targets of its group. */
void func_L10_004D5A98(Moby *moby) {
    Vars *vars = moby->vars;
    Sub50 *s50;
    Sub310 *s310;
    Sub200 *s200;
    Sub290 *s290;
    Sub3A0 *s3A0;
    Moby *owner;
    s16 *p;
    f32 dist;
    s32 value;

    if (D_0021E714 == 0 && (value = D_0021E718) == 1) {
        moby->f64 = 0;
    }
    value = 0x96;
    moby->f32 = value;
    moby->f30 = 0xFF;
    func_00484A60(moby);
    func_00489328(moby, 1.0f, 0.5f, 2.0f, 6.0f);
    func_00489398(moby, 0.040000003f, 0.040000003f, 0.14000002f, 0.14000002f, 0.080000006f, 0.080000006f, vars->f44C * 0.01f * 0.020000001f);
    func_00489438(moby, 0.041887905f, 0.041887905f, 3.4906588f);
    s50 = (Sub50 *)((u8 *)vars + 0x50);
    s50->x10 = 0.5f;
    s50->x14 = 0.5f;
    *(s32 *)((u8 *)vars + 0x50) |= 0x302;
    func_00489290(moby, 0);
    func_00484EB0(moby, D_0039AC50, 0);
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
    func_L01_005B4F98(moby, 5, 3, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    s290->x11 = 1;
    s3A0 = (Sub3A0 *)((u8 *)vars + 0x3A0);
    s3A0->x4 = 1.0f;
    s3A0->x8 |= 4;
    moby->flags |= 0x10;
    func_L01_0056CA60((u8 *)vars + 0x3D8);
    if (!(vars->f444 = func_00472E40(2))) {
        vars->f444 = -1;
    }
    owner = D_00294440[vars->f3FC];
    if (owner != 0) {
        func_L10_004D59E8(owner);
        dist = func_L10_004D6118(owner, moby->position);
        vars->f430 = vu0_set_w(vars->f430, vu0_w_float(dist));
        for (p = D_00288DA0[moby->f21];
             moby->f21 != 0xFF && moby->f21 <= D_002229E0 && p != 0 && (p[-1] >= 0 || p == D_00288DA0[moby->f21]);
             p++) {
            Moby *member = (Moby *)((s32)D_00222994 + ((*p & 0x7FFF) << 8));

            if (member == 0) {
                break;
            }
            if (member->cls == 0x209A && member->f20 != 0 && member != moby && moby->vars->f444 != 0) {
                vars->f444 = moby->vars->f444;
            }
        }
    }
    if (vars->f3F8 != 0 && vars->f3F9 != 0) {
        func_00474368(moby, 2, 1);
    } else {
        func_L10_004D5F10(moby, 1);
    }
}
