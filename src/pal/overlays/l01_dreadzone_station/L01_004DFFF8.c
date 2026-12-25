#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x8C];
    u8 *data;
} Moby;

typedef struct {
    u8 pad0[0x6C];
    s32 f6C;
    u8 pad70[4];
    s32 f74;
    u8 pad78[4];
    s32 f7C;
    s32 f80;
} Data;

extern s32 func_00453CE8(s32 *);
extern s32 func_0047C548(void *);
extern u8 *func_0047C510(void *);
extern s32 func_0047C378(u128, s32);
extern void func_004E2EF0(s32, s32, void *);
extern s32 func_0045E850(s32);
extern void func_L01_005DBFC8(s32, s32, s32, s32);
extern void func_L01_005DBFA0(s32, s32, s32);
extern void *D_0028CB20[];
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;

/* Per-frame update of a capture objective: tags the linked objects, checks whether one of
 * them is in range, advances the timer and shows the percentage to one or both players. */
void func_L01_004DFFF8(Moby *moby) {
    Data *d = (Data *)moby->data;
    Moby *m;
    s32 found = 0;
    s32 i = 0;
    s32 old;
    s32 now;

    func_00453CE8((s32 *)((u8 *)d + 0x7C));
    m = D_0028CB20[0];
    for (i = 0; m != 0; m = D_0028CB20[++i]) {
        if (func_0047C548(m) == 0x10) {
            u8 *p = func_0047C510(m);
            if (p != 0) {
                *(s32 *)(p + 0x30) = d->f6C;
            }
        }
        if (func_0047C548(m) == 8 || func_0047C548(m) == 0x10) {
            if (func_0047C378(m->pos, d->f6C) != 0) {
                found = 1;
                break;
            }
        }
    }
    old = (s32)((f32)d->f80 / (f32)(s32)((f32)d->f74 * 50.0f) * 100.0f);
    if (found) {
        func_00453CE8((s32 *)((u8 *)d + 0x80));
    }
    now = (s32)((f32)d->f80 / (f32)(s32)((f32)d->f74 * 50.0f) * 100.0f);
    if (old != now) {
        func_004E2EF0(0, 0x110, moby);
    }
    func_L01_005DBFC8(0, func_0045E850(0x363C), now, 100);
    func_L01_005DBFA0(0, func_0045E850(0x255D), d->f7C);
    if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
        func_L01_005DBFC8(1, func_0045E850(0x363C), now, 100);
        func_L01_005DBFA0(1, func_0045E850(0x255D), d->f7C);
    }
}
