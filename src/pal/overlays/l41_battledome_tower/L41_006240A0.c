#include "common.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} Slot;

typedef struct {
    u8 pad0[0x20];
    Slot e[1];
} SlotTable;

extern s32 D_00245D90[];
extern s32 *D_0021DE2C;
extern s32 D_0021DF4C;
extern s32 D_002235B8;
extern SlotTable D_0036D600;
extern s32 D_00398418[];
extern char (*D_L00_0021E070)[16];
extern char D_002207E8[];
extern u8 D_00171DB8[];

extern void func_00454B68(s32);
extern const char *func_0045E850(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0011AB04(char *);
extern void func_00455288(f32, f32, f32, unsigned long, char *, s32, f32, s32, s32, unsigned long, f32, f32);
extern void func_00457E60(f32, f32, unsigned long, char *, s32, f32);

s32 func_L41_006240A0(void)
{
    char buf[0x200];
    s32 old;
    s32 y;
    s32 step;
    f32 scale;
    s32 n;
    s32 k;
    s32 i;
    s32 a;
    s32 b;
    f32 zero;
    Slot *e;
    const char *str;
    f32 fy;
    s32 len;

    if (D_00245D90[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 0xF;
    switch (*D_0021DE2C) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 0xC;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        return 0;
    }
    old = D_0021DF4C;
    if (*D_0021DE2C >= 2) {
        func_00454B68(0);
    }
    n = 2;
    if (*D_0021DE2C <= n) {
        n = 3;
    }
    k = D_002235B8;
    if (k != 0) {
        y += k * step;
        n -= k;
        if (n < 0) {
            n = 0;
        }
    }
    zero = 0.0f;
    for (i = 0; i < n; i++) {
        if (D_0036D600.e[i].x10 > 0) {
            continue;
        }
        if (D_0036D600.e[i].xC == 0) {
            continue;
        }
        b = D_0036D600.e[i].x4;
        a = D_0036D600.e[i].x0;
        if (b >= 0 && a >= 0) {
            str = func_0045E850(D_00398418[D_0036D600.e[i].x8]);
            func_0011D920(buf, D_002207E8, D_L00_0021E070[a], str, D_L00_0021E070[b]);
            if (D_00171DB8[0xB3] != 0) {
                fy = (f32)y;
                len = func_0011AB04(buf);
                func_00455288(13.0f, fy, scale * 0.75f, (s32)0x90FFFFFF, buf, len, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
            } else {
                fy = (f32)y;
                len = func_0011AB04(buf);
                func_00457E60(13.0f, fy, (s32)0x90FFFFFF, buf, len, scale);
            }
            y += step;
        }
    }
    func_00454B68(old);
    return 0;
}
