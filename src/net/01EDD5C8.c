/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011A2DC();
extern void func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 D_00169D28;
extern u8 D_0016A080[];
extern s32 D_1BC91C;
extern void (*D_1BCB14)(void *, s32);
extern s32 D_21D990;

typedef struct {
    u8 f0[0x15];
    u8 pad15[3];
    s32 f18;
    s32 f1C;
    u8 f20[4];
    u8 f24[0x80];
    u8 fA4[0x80];
    u8 f124[4];
    u8 f128[0x100];
    u8 f228[4];
    u8 f22C[4];
    u8 f230[4];
    u8 f234[8];
    u8 f23C[0x80];
    u8 f2BC[0x80];
    char f33C[0x80];
    s8 f3BC;
} Rec;

/* Unpacks a record from the byte stream at arg3 into a stack copy (optional blocks gated by its flags word), applies the flags to D_00169D28, calls the hook at D_1BCB14 and returns the bytes read. */
s32 func_01EDD5C8(s32 x0, s32 x1, s32 x2, u8 *arg3)
{
    Rec rec;
    u8 *p;

    func_0011A518(&rec, 0, 0x3C0);
    p = arg3;
    __builtin_memcpy(rec.f0, p, 0x15);
    p += 0x15;
    __builtin_memcpy(&rec.f18, p, 4);
    p += 4;
    __builtin_memcpy(&rec.f1C, p, 4);
    p += 4;
    if (rec.f1C & 4) {
        __builtin_memcpy(rec.f20, p, 4);
        p += 4;
    }
    if (rec.f1C & 8) {
        __builtin_memcpy(rec.f24, p, 0x80);
        p += 0x80;
    }
    if (rec.f1C & 0x10) {
        __builtin_memcpy(rec.fA4, p, 0x80);
        p += 0x80;
        __builtin_memcpy(rec.f124, p, 4);
        p += 4;
    }
    if (rec.f1C & 0x20) {
        __builtin_memcpy(rec.f128, p, 0x100);
        p += 0x100;
    }
    if (rec.f1C & 0x40) {
        __builtin_memcpy(rec.f228, p, 4);
        p += 4;
        __builtin_memcpy(rec.f22C, p, 4);
        p += 4;
        __builtin_memcpy(rec.f230, p, 4);
        p += 4;
    }
    if (rec.f1C & 0x80) {
        __builtin_memcpy(rec.f234, p, 8);
        p += 8;
        __builtin_memcpy(rec.f23C, p, 0x80);
        p += 0x80;
    }
    if (rec.f1C & 0x100) {
        __builtin_memcpy(rec.f2BC, p, 0x80);
        p += 0x80;
    }
    if (rec.f1C & 0x200) {
        if (func_0011A2DC(&rec, D_0016A080, 0x15) == 0) {
            func_0011AFC8(rec.f33C, (char *)D_0016A080 + 0x15, 0x80);
        } else {
            rec.f18 = -0x3C6;
        }
    }
    rec.f3BC = *p++;
    if (rec.f3BC == 1) {
        if ((u32)rec.f18 < 2) {
            D_00169D28 |= rec.f1C;
        } else {
            D_00169D28 = D_21D990;
        }
    }
    if (D_1BCB14 != 0) {
        D_1BCB14(&rec, D_1BC91C);
    }
    return p - arg3;
}
