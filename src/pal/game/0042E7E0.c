/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[4];
    f32 *f4;
} Joint;

typedef struct {
    u8 pad0[0x18];
    Joint *f18;
} Part;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
    u8 pad28[0x50 - 0x28];
    Part *f50;
    u8 pad54[0x5C - 0x54];
    Part *f5C;
} Class;

typedef struct {
    s32 *f0;
    u8 pad4[0x1C - 4];
    s32 *f1C;
    u8 pad20[0x34 - 0x20];
    s32 *f34;
    u8 pad38[0x50 - 0x38];
    f32 f50;
    s32 f54;
    u8 pad58[0x64 - 0x58];
    f32 f64;
    s32 f68;
    u8 pad6C[0x74 - 0x6C];
    s16 f74;
    u8 pad76[0x7A - 0x76];
    s16 f7A;
    u8 pad7C[0x80 - 0x7C];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 pad83[0x86 - 0x83];
    u8 f86;
    u8 pad87[0xC8 - 0x87];
    s32 fC8;
    u8 padCC[0xE0 - 0xCC];
    s32 fE0;
    u8 padE4[0xF0 - 0xE4];
    f32 fF0;
    f32 fF4;
    u8 padF8[0x128 - 0xF8];
    s32 f128;
    u8 pad12C[0x1B0 - 0x12C];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x1C8 - 0x1B8];
    s32 f1C8;
    u8 pad1CC[0x200 - 0x1CC];
    vu0_q f200;
    u8 pad210[0x290 - 0x210];
    s32 f290[4];
    Moby *f2A0;
    s32 f2A4;
    f32 f2A8;
    f32 f2AC;
    s32 f2B0;
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    Moby *f2C0;
    u8 pad2C4[0x2D0 - 0x2C4];
    vu0_q f2D0;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u16 f32_;
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u16 f74;
    u8 pad76[0x98 - 0x76];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[4];
    u16 fB4;
    u8 padB6[0xBC - 0xB6];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    union {
        vu0_q q;
        f32 f[4];
    } fF0;
};

typedef struct {
    u8 pad0[0x5C];
    Moby *f5C;
    u8 pad60[0xD0 - 0x60];
    f32 fD0;
    f32 fD4;
    u8 padD8[0x120 - 0xD8];
    vu0_q f120;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x18 - 8];
    Moby *f18;
} Target;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
} Hero;

extern s32 is_online_game[1];
s32 D_002211CC = 0;
s32 D_002211D0 = 0;
s32 D_002211D4 = 0;
s32 D_002211D8 = 0;
extern s32 D_00228220[];
extern s32 D_002284E0[];
extern s32 D_002287A0[];
extern s32 D_00228A60[];
extern void *libc_memset(void *, s32, u32);
extern s32 func_001633D8(void);
extern void func_0042F208(Moby *, s32);
extern void func_0042F508(Moby *, s32);
extern void func_0042F970(Moby *);
extern f32 func_00454208(f32, f32);
extern Moby *func_0046C1F0(s32, s32);
extern void moby_update_bounds(Moby *);
extern s32 func_00472E40(s32);
extern void func_00474368(Moby *, s32, s32);
extern Motion *func_00476ED0(Moby *);
extern Target *func_00476F70(Moby *);
extern s16 func_0047C548(void *);
extern void func_0047C570(Moby *, s32);
extern void func_00484A60(Moby *);
extern void func_00484EB0(Moby *, void *, s32);
extern u8 func_00489290(Moby *, s32);
extern s32 func_004892E0(Moby *);
extern void func_00489328(Moby *, f32, f32, f32, f32);
extern void func_00489398(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00489438(Moby *, f32, f32, f32);
extern void func_004E29B8(Moby *, s32);
extern Hero *func_00511CD8(void);
extern s32 func_00511D80(Moby *);

/* The angle from one point to another over the ground. */
static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Turns a vehicle's wreck into one that can be ridden: a kind (at random for a kind above 3), its place and sizes, what
 * it takes over from the wreck's motion and health, and the state it starts in; the wreck is hidden. */
Moby *func_0042E7E0(Moby *from, s32 time, u32 kind) {
    Moby *moby;
    Vars *vars;
    Motion *motion;
    Target *target;
    s32 oclass;
    s32 pick;

    pick = func_001633D8() % 4;
    if (kind <= 3) {
        pick = kind;
    }
    switch (pick) {
    case 0:
        oclass = 0x2692;
        break;
    case 1:
        oclass = 0xE7D;
        break;
    case 2:
        oclass = 0x1BC3;
        break;
    case 3:
        oclass = 0x10E;
        break;
    }
    moby = func_0046C1F0(oclass, 0x2E0);
    if (moby != 0) {
        moby->f30 = 0xFF;
        moby->f32_ = 0x40;
        moby->f31 = 1;
        vars = moby->fAC;
        moby->f10 = from->f10;
        moby->fB4 = from->fB4;
        if (func_00472E40(2)) {
            moby->fF0.q = from->fF0.q;
        } else {
            moby->fF0.f[2] = yaw_to(func_00511CD8()->fA0, moby->f10);
        }
        moby->f34 |= 0x20;
        moby->f70 = moby->f24->f24;
        moby->f98 = moby->f24->f10;
        vars->f2B4 = -1;
        vars->f2B8 = -1;
        vars->f1C = &vars->fE0;
        vars->f0 = (s32 *)&vars->f50;
        vars->f34 = vars->f290;
        func_00484A60(moby);
        func_00489328(moby, 0.5f, 0.5f, 1.0f, 5.0f);
        func_00489398(moby, 0.006f, 0.006f, 0.20000002f, 0.20000002f, 0.020000001f, 0.020000001f, 0.020000001f);
        func_00489438(moby, 0.0050265486f, 0.0050265486f, 0.25132743f);
        vars->fE0 |= 2;
        vars->f1C8 = -1;
        vars->f128 = -1;
        vars->f2BC = 0;
        vars->fF0 = 0.25f;
        vars->fF4 = 0.25f;
        {
            Motion *motion = func_00476ED0(from);

            if (motion != 0) {
                vars->f1B4 = motion->fD4;
                vars->f1B0 = motion->fD0;
                vars->f200 = motion->f120;
            }
        }
        vars->f80 = 20;
        vars->f82 = 5;
        {
            Target *target = func_00476F70(from);

            if (target != 0) {
                vars->f54 = target->f4;
                vars->f50 = (target->f4 >> 1) > 0 ? target->f4 >> 1 : 1;
                vars->f74 = 1;
                vars->f68 = (s32)target->f18;
            }
        }
        vars->fC8 |= 0x400800;
        vars->f86 = 1;
        vars->f64 = 0.5f;
        vars->f7A = 100;
        func_0047C570(moby, 0x40);
        vars->f2A4 = time;
        vars->f2A0 = from;
        vars->f2A8 = from->f70 / from->f24->f24;
        target = func_00476F70(from);
        if (target != 0 && target->f18 != 0) {
            vu0_q way = vu0_resize_copy(vu0_sub_xyz(moby->f10, target->f18->f10), 15.0f);

            vars->f2D0 = vu0_add_xyz(moby->f10, way);
            func_00474368(moby, 2, -1);
        } else {
            if (moby->fBC == 0x1BC3) {
                func_0042F970(moby);
            }
            func_00474368(moby, 0, -1);
        }
        if (oclass == 0x2692) {
            if (D_002211CC == 0) {
                libc_memset(D_00228220, 0, 4);
                D_002211CC = 1;
            }
            func_00484EB0(moby, D_00228220, 0);
            if (func_0047C548(from) == 0x10) {
                moby->f70 = moby->f24->f24 * 0.9f;
            } else if (!func_004892E0(from)) {
                moby->f70 = moby->f24->f24;
                moby->f74 |= 1;
                func_00489290(moby, 0);
            } else {
                moby->f70 = moby->f24->f24 * 1.05f;
                moby->f74 |= 2;
            }
            if (moby->f24->f5C->f18->f4 != 0) {
                moby->f24->f5C->f18->f4[3] = 0.02877f;
            }
            func_00474368(moby, 6, -1);
        }
        if (oclass == 0xE7D) {
            if (D_002211D0 == 0) {
                libc_memset(D_002284E0, 0, 4);
                D_002211D0 = 1;
            }
            func_00484EB0(moby, D_002284E0, 0);
            if (func_0047C548(from) == 0x10) {
                moby->f70 = moby->f24->f24 * 0.9f;
            } else {
                moby->f70 = moby->f24->f24;
            }
            if (moby->f24->f50->f18->f4 != 0) {
                moby->f24->f50->f18->f4[3] = 0.02877f;
            }
            func_0042F208(moby, 0);
            func_00474368(moby, 11, -1);
        }
        if (oclass == 0x10E) {
            if (D_002211D4 == 0) {
                libc_memset(D_002287A0, 0, 4);
                D_002211D4 = 1;
            }
            func_00484EB0(moby, D_002287A0, 0);
            moby->f70 = moby->f24->f24;
            if (is_online_game[0] != 1) {
                func_0042F508(moby, 0);
            }
            func_00474368(moby, 3, -1);
        }
        if (oclass == 0x1BC3) {
            if (D_002211D8 == 0) {
                libc_memset(D_00228A60, 0, 4);
                D_002211D8 = 1;
            }
            func_00484EB0(moby, D_00228A60, 0);
            if (func_0047C548(from) == 0x10) {
                moby->f70 = moby->f24->f24;
            } else {
                moby->f70 = moby->f24->f24 * 1.25f;
                moby->f74 |= 3;
            }
            if (is_online_game[0] != 1) {
                func_0042F508(moby, 0);
            }
            func_00474368(moby, 3, -1);
        }
        if (!func_00511D80(vars->f2A0)) {
            from->f34 |= 0x41;
            from->f34 &= ~0x1000;
            from->f98 = 0;
            func_004E29B8(from, 1);
            from->f34 |= 2;
        }
        motion = func_00476ED0(from);
        if (motion != 0 && motion->f5C != 0) {
            motion->f5C->f34 |= 0x41;
            motion->f5C->f34 &= ~0x1000;
            motion->f5C->f98 = 0;
            func_004E29B8(motion->f5C, 1);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
