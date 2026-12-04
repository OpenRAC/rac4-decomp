#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;

extern Target D_002424C0[];
extern u8 *D_003660F8[10];
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_0021DE40;
extern s32 *D_0021DE2C;
extern Slot D_00230380[];
struct { s32 v[1]; } D_002227D0 = { { 0 } };
extern s32 D_002227D4;

extern s32 func_L01_0050C478(u8 *);
extern s32 func_L01_0050C3C0(u8 *);
extern void func_L01_0050C350(u8 *);
extern s32 func_00453D80(void *);
extern u8 *func_004756A8__pal(u8 *, s32, s32);
extern void func_004E2EF0(s32, s32, u8 *);
extern s32 func_00472E70(s32, s32);
extern s32 func_L01_005B2560(void *);
extern void func_00477AD0(u8 *, s32);
extern void func_L00_0061E5D0(u8 *, s32, s32);
extern void func_L00_0065B788(f32);
extern s32 func_L01_005A5EB0(void *);
extern void func_L00_005F3FC8(void *);
extern u8 *func_00511CC0(s32);
extern s32 func_00453CE8(void *);
extern s32 func_L01_0050BEF0(u8 *);
extern void func_00474148(void *, s32, s32, f32);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_L01_00572A68(s32, s32, s32);

s32 func_L01_0050BA38(u8 *self) {
    u8 *vars = *(u8 **)(self + 0xAC);
    u8 *hit;
    u8 *pl;
    s32 ok;
    s32 i;
    f32 lim;
    s32 range;
    s32 snd;
    s32 id;

    if (func_L01_0050C478(self) != 0) {
        if (vars[0x5D0] != 0 && func_L01_0050C3C0(self) != 0) {
            func_L01_0050C350(self);
        }
        return 0;
    }
    func_00453D80(vars + 0x60F);
    range = *(s32 *)(vars + 0x2F8);
    if (self[0x2C] == 0xFF || (&D_002424C0[0] + self[0x2C])->moby != self) {
        hit = NULL;
    } else {
        hit = func_004756A8__pal(self, range, 0);
    }
    if (hit != NULL && *(u8 **)(hit + 0x20) != NULL) {
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x2106 || *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x210B) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(hit + 0x2C) *= 0.25f;
        }
        if (vars[0x60F] == 0) {
            func_004E2EF0(0x16, 0, self);
            vars[0x60F] = func_00472E70(0xC, 0x19);
        }
    }
    ok = 1;
    if (*(f32 *)(D_003660F8[0] + 0x2E20) <= 0.0f) {
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1 && *(f32 *)(D_003660F8[1] + 0x2E20) <= 0.0f) {
            ok = 0;
        } else if (D_0021E8A4 != 0 || D_0021E8A8 != 1) {
            ok = 0;
        }
    }
    if (ok) {
        func_L01_005B2560(self);
    } else {
        self[0x2C] = 0xFF;
    }
    func_00477AD0(self, 0);
    func_L00_0061E5D0(self, 7, -1);
    func_L00_0065B788(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    func_L01_005A5EB0(self);
    if (*(s16 *)(vars + 0x2AA) == 0 && *(s32 *)(vars + 0x6C8) <= 0) {
        func_L00_005F3FC8(self);
    }
    for (i = 0; i < *D_0021DE2C; i++) {
        Slot *e = &D_00230380[i];
        if (e->x144 == NULL) {
            e->x144 = self;
            e->x148 = 0;
        }
    }
    vars[0x5FA] = 0;
    pl = func_00511CC0(0);
    func_00453CE8(vars + 0x788);
    if (func_L01_0050BEF0(self) != 0 && *(f32 *)(pl + 0x2E20) < *(f32 *)(vars + 0x78C)) {
        *(s32 *)(vars + 0x788) = 100;
    }
    *(f32 *)(vars + 0x78C) = *(f32 *)(pl + 0x2E20);
    if (D_0021DE40 % 14 == 0) {
        *(u128 *)(vars + 0x6D0) = *(u128 *)(vars + 0x6E0);
        *(u128 *)(vars + 0x6E0) = *(u128 *)(vars + 0x6F0);
        *(u128 *)(vars + 0x6F0) = *(u128 *)(vars + 0x310);
    }
    if (*(s32 *)(vars + 0x6C8) > 0) {
        *(s32 *)(vars + 0x50) &= ~1;
    } else {
        *(s32 *)(vars + 0x50) |= 1;
    }
    if (func_L01_0050BEF0(self) != 0 && self[0x69] != 4) {
        lim = D_002227D0.v[self[0x69] - 1];
        if (*(f32 *)(vars + 0x280) <= lim) {
            *(f32 *)(vars + 0x280) = lim;
            if (self[0x54] != 0x19) {
                func_00474148(self, 0x19, 8, 0.0f);
            }
            func_00474368(self, 0x12, -1);
            switch (self[0x69]) {
            case 1:
                snd = 0x2ACD;
                id = 0x421;
                break;
            case 2:
                snd = 0x2AE0;
                id = 0x434;
                break;
            case 3:
                snd = 0x2ADD;
                id = 0x431;
                break;
            default:
                goto skip;
            }
            func_L01_00572A68(snd, id, 2);
            *(s32 *)(vars + 0x810) = D_0021DE40;
        }
    }
skip:
    if (*(f32 *)(vars + 0x280) <= (f32)D_002227D4 && self[0x69] == 4) {
        func_L01_00572A68(0x2ADF, 0x433, 2);
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (self[0x69] != 4) {
            return 0;
        }
        *(f32 *)(vars + 0x280) = 0.0f;
        if (self[0x54] != 0x1A) {
            func_00474148(self, 0x1A, 8, 0.0f);
        }
        vars[0x85] = 2;
        func_00474368(self, 0x1A, 5);
    }
    return 0;
}
