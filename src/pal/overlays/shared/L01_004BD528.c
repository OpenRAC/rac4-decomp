/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern void func_0047BC38(s32 arg0, s32 arg1);
extern void func_L01_0056E7F8(void *);
extern void func_L01_005A8928(u8 *obj);
extern s32 moby_pool_release(void *object);
extern void moby_set_state(void *o, u8 state, s32 type);
extern char *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0047B9B8(void *arg0, void *arg1);
extern void func_004709A8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void func_004700B0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// Enters state 3 (0x74): sets up the vars (0xF4 at least 2, else 10; 0x104 = half the f70 scale;
// 0xF8 defaults to 3), calls `moby_set_state` with 7 or 8 (9 when vars 0x258 is 0), creates the class
// 0x2007 object once at the same scale, raises a colour below 0x20 to 0x60, clears vars 0x2A4..0x2BC
// and bit 0x1000 of 0x34. Returns 0 at once if f20 is set, else 1.
s32 func_L01_004BD528(u8 *self)
{
    u8 *vars;
    s32 n;
    f32 scale;
    u8 *child;
    s32 rgb[3];

    if (self[0x20] != 0) {
        return 0;
    }
    vars = *(u8 **)(self + 0xAC);
    if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
        self[0x64] = 0;
    }
    *(s16 *)(vars + 0x6C) = 1;
    *(s16 *)(vars + 0x6A) = 7;
    func_0047BC38((s32)self, 0x10);
    vars[0x120] = 0x14;
    vars[0x122] = 0xE;
    vars[0x126] = 0;
    n = 10;
    if (*(s32 *)(vars + 0xF4) >= 2) {
        n = *(s32 *)(vars + 0xF4);
    }
    scale = *(f32 *)(self + 0x70) / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
    *(s32 *)(vars + 0xF4) = n;
    *(f32 *)(vars + 0xF0) = n;
    *(f32 *)(vars + 0x104) = scale * 0.5f;
    vars[0xF8] = vars[0xF8] ? vars[0xF8] : 3;
    *(s32 *)(vars + 0xE8) = 4;
    *(f32 *)(vars + 0xE4) = 1.5f;
    vars[0xE0] = 0;
    *(u16 *)(self + 0x36) |= 0x10;
    if (vars[0x258] != 0) {
        func_L01_0056E7F8(self);
        if (vars[0x259] == 0) {
            func_L01_005A8928(self);
            moby_set_state(self, 7, -1);
        } else {
            moby_set_state(self, 8, -1);
        }
        if (*(u8 **)(vars + 0x2C0) == 0) {
            child = func_0046C1F0(0x2007, 0x80);
            *(u8 **)(vars + 0x2C0) = child;
            if (child != 0) {
                func_0047B9B8(child, self);
                *(f32 *)(*(u8 **)(vars + 0x2C0) + 0x70) = *(f32 *)(*(u8 **)(*(u8 **)(vars + 0x2C0) + 0x24) + 0x24) * (*(f32 *)(self + 0x70) / *(f32 *)(*(u8 **)(self + 0x24) + 0x24));
            }
        }
    } else {
        func_L01_0056E7F8(self);
        moby_pool_release(self);
        func_L01_005A8928(self);
        moby_set_state(self, 9, -1);
    }
    *(s16 *)(self + 0x74) = 3;
    func_004709A8(self, &rgb[0], &rgb[1], &rgb[2]);
    if (rgb[0] < 0x20 && rgb[1] < 0x20 && rgb[2] < 0x20) {
        func_004700B0(self, 0x60, 0x60, 0x60);
    }
    *(s32 *)(vars + 0x2A8) = 0;
    *(s32 *)(vars + 0x2AC) = 0;
    *(s32 *)(vars + 0x2B0) = 0;
    *(s32 *)(vars + 0x2B4) = 0;
    *(s32 *)(vars + 0x2A4) = 0;
    *(s32 *)(vars + 0x2BC) = 0;
    *(u16 *)(self + 0x34) &= 0xEFFF;
    return 1;
}
