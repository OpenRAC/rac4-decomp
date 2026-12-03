/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Slot {
    s32 f0;
    s32 f4;
    u8 f8[8];
    s32 f10;
    s32 f14;
} Slot;

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA95C0(s32 *);
extern void func_01EAAA90(u8, u8, void *);
extern void *func_01EAAEB8(s32, s32, s32, void *);
extern s32 func_01EAB270();

typedef struct __attribute__((packed)) Rec {
    u8 f0[2];
    u16 f2;
    u8 f4[12];
    s32 f10;
} Rec;

/* Copies the 20-byte record at arg3, runs the matched slot's callback when its counter fills, and returns the record length + 0x14. */
s32 func_01EAB0B8(s32 arg0, s32 arg1, s32 arg2, Rec *arg3) {
    Rec rec;
    void *sp20;
    u8 *s0;
    s32 v0;

    v0 = 2;
    sp20 = NULL;
    if (arg3 != NULL) {
        rec = *arg3;
        s0 = func_01EAAEB8(arg0, arg1, arg2, &rec);
        if (s0 != NULL) {
            s32 n;
            s32 total;

            func_0011A370((u8 *) (*(s32 *)(s0 + 0x30) + rec.f10), (u8 *)arg3 + 0x14, rec.f2);
            total = ((Slot *)s0)->f10;
            ((Slot *)s0)->f14 = ((Slot *)s0)->f14 + 1;
            n = *(u16 *)((u8 *)&rec + 2);
            ((Slot *)s0)->f10 = total + n;
            func_01EAB270(s0 + 0x24, n);
            if (*(s32 *)(s0 + 0x14) == *(s32 *)(s0 + 0x4)) {
                func_01EAAA90(s0[0x2C], s0[0x2D], &sp20);
                if (sp20 != NULL) {
                    ((void (*)(s32, s32, s32, s32))sp20)(*(s32 *)(s0 + 0x18), *(s32 *)(s0 + 0x1C), *(s32 *)(s0 + 0x20), *(s32 *)(s0 + 0x30));
                }
                func_01EA95C0((s32 *)(s0 + 0x30));
                *(s32 *)s0 = 0;
            }
        }
        v0 = rec.f2 + 0x14;
    }
    return v0;
}
