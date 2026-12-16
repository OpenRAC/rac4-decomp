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

extern Pad_001EE680 D_001EE600;
extern Ctx_0074C950 *D_00220D14;

extern void func_L00_007647B0(s32 id);
extern void func_L00_00747D90(Self_0074C950 *);
extern void func_L00_005FED90(s32, s32, s32);
extern void func_L00_00747638(Self_0074C950 *);
extern void func_L00_00747908(Self_0074C950 *);
extern void func_L00_00747798(Self_0074C950 *);
extern void func_L00_00747890(Self_0074C950 *);
extern void func_L00_00747A58(Self_0074C950 *);
extern void func_L00_007473D0(Self_0074C950 *);
extern void func_L00_00747C60(Self_0074C950 *);
extern s32 func_L00_007479D0(Self_0074C950 *);
extern void func_L00_00747F28(Self_0074C950 *);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(Ctx_0074C950 *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

s32 func_L00_00747DA0(Self_0074C950 *self) {
    Menu_0074C950 *m;
    Menu_0074C950 *open;
    Ctx_0074C950 *ctx;
    s32 a;
    s32 b;

    if (D_001EE600.flags & 0x40) {
        self->x298 = 1;
    }
    m = D_00220D14->menu;
    open = 0;
    if (m != 0 && m->active == 1) {
        open = m;
    }
    if (open != 0) {
        return 1;
    }
    if (D_001EE600.flags & 0x10) {
        func_L00_007647B0(0x12);
        func_L00_00747D90(self);
        D_00220D14->state = 0x17;
        func_L00_005FED90(0, 0, 0x400);
    }
    func_L00_00747638(self);
    func_L00_00747908(self);
    func_L00_00747798(self);
    func_L00_00747890(self);
    func_L00_00747A58(self);
    func_L00_007473D0(self);
    func_L00_00747C60(self);
    if (func_L00_007479D0(self) != 0) {
        ctx = D_00220D14;
        a = func_0045E038(0xFDD);
        b = func_0045E038(0x305C);
        if (func_L00_00719A28(ctx, a, b, 0x14, 0.6f, 0, 0, 0) == 4) {
            func_L00_00747F28(self);
            return 1;
        }
        self->x294 = 0;
    }
    return 1;
}
