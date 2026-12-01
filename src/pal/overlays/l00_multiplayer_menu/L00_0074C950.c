#include "common.h"

typedef struct {
    u8 _p0[0x1A4];
    u32 flags;
} Pad_001EE680;

typedef struct {
    u8 _p0[0xA8];
    u8 active;
} Menu_0074C950;

typedef struct {
    u8 _p0[0x108];
    Menu_0074C950 *menu;
    u8 _p10C[0xC];
    s32 state;
} Ctx_0074C950;

typedef struct {
    u8 _p0[0x294];
    u8 x294;
    u8 _p295[3];
    u8 x298;
} Self_0074C950;

extern Pad_001EE680 D_001EE680;
extern Ctx_0074C950 *D_00220DD4;

extern void func_L00_007697C0(s32 id);
extern void func_L00_0074C940(Self_0074C950 *);
extern void func_L00_00601990(s32, s32, s32);
extern void func_L00_0074C1E8(Self_0074C950 *);
extern void func_L00_0074C4B8(Self_0074C950 *);
extern void func_L00_0074C348(Self_0074C950 *);
extern void func_L00_0074C440(Self_0074C950 *);
extern void func_L00_0074C608(Self_0074C950 *);
extern void func_L00_0074BF80(Self_0074C950 *);
extern void func_L00_0074C810(Self_0074C950 *);
extern s32 func_L00_0074C580(Self_0074C950 *);
extern void func_L00_0074CAD8(Self_0074C950 *);
extern s32 func_0045E850(s32);
extern s32 func_L00_0071D890(Ctx_0074C950 *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

s32 func_L00_0074C950(Self_0074C950 *self) {
    Menu_0074C950 *m;
    Menu_0074C950 *open;
    Ctx_0074C950 *ctx;
    s32 a;
    s32 b;

    if (D_001EE680.flags & 0x40) {
        self->x298 = 1;
    }
    m = D_00220DD4->menu;
    open = 0;
    if (m != 0 && m->active == 1) {
        open = m;
    }
    if (open != 0) {
        return 1;
    }
    if (D_001EE680.flags & 0x10) {
        func_L00_007697C0(0x12);
        func_L00_0074C940(self);
        D_00220DD4->state = 0x17;
        func_L00_00601990(0, 0, 0x400);
    }
    func_L00_0074C1E8(self);
    func_L00_0074C4B8(self);
    func_L00_0074C348(self);
    func_L00_0074C440(self);
    func_L00_0074C608(self);
    func_L00_0074BF80(self);
    func_L00_0074C810(self);
    if (func_L00_0074C580(self) != 0) {
        ctx = D_00220DD4;
        a = func_0045E850(0xFDD);
        b = func_0045E850(0x305C);
        if (func_L00_0071D890(ctx, a, b, 0x14, 0.6f, 0, 0, 0) == 4) {
            func_L00_0074CAD8(self);
            return 1;
        }
        self->x294 = 0;
    }
    return 1;
}
