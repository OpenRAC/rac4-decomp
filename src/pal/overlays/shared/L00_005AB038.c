/* cflags: -ffast-math @divpad */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Ent {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    u8 pad20[0x28];
    s32 x48;
} Ent;

typedef struct Hdr {
    u8 *x0[2];
    u8 pad8[0x1C - 0x8];
    u16 x1C;
    u8 pad1E[0x22 - 0x1E];
    s16 x22;
    u8 pad24[0x26 - 0x24];
    s16 x26;
    u8 pad28[0x2C - 0x28];
    s32 x2C;
    s32 x30;
    s32 x34;
    u8 pad38[0x378 - 0x38];
    s32 x378;
    s32 x37C;
} Hdr;

extern Hdr D_0023A840;
extern Ent D_0023ABD8[];
extern void *D_001DFD74[];
s32 D_0021E458 = 0;
extern f32 D_00222290;

extern void func_004492A8(s32);
extern void func_004E8D80(void *, void *, s32, s32);
extern void func_L00_005AC050(void);
extern void func_L00_005ABDB8(s32, f32);
extern void func_L00_005AB510(s32, f32);
extern void func_0044A2A0(s32, s32, s32, s32);
extern void func_004493D8(void);

void func_L00_005AB038(void) {
    s32 i;
    s32 next;
    s32 j;
    s32 n;
    f32 f;
    f32 a;

    if (D_0023A840.x26 != 0) {
        func_004492A8(0);
        func_004E8D80(D_0023A840.x0[(s16)(D_0023A840.x1C ^ 1)] + 0x10, D_001DFD74[0], 0x200, 0x1A0);
        func_L00_005AC050();
        switch (D_0023ABD8[D_0023A840.x22].x18) {
        case 0:
            for (i = 0; i < D_0023ABD8[D_0023A840.x22].x1C; i++) {
                n = (D_0021E458 * 5 + 2) / 6;
                if (D_0023A840.x2C < n) {
                    f = (f32)D_0023A840.x2C / (f32)n;
                } else if (D_0023ABD8[D_0023A840.x22].x48 - n < D_0023A840.x2C) {
                    f = (f32)(D_0023ABD8[D_0023A840.x22].x48 - D_0023A840.x2C) / (f32)n;
                } else {
                    f = 1.0f;
                }
                func_L00_005ABDB8(i, f);
            }
            break;
        case 1:
        case 2:
            for (j = 0; j < D_0023ABD8[D_0023A840.x22].x1C; j = next) {
                next = j + 1;
                func_L00_005AB510(j, 1.0f - ((f32)D_0023A840.x2C - (f32)(D_0023ABD8[D_0023A840.x22].x1C - next) * (f32)D_0023A840.x378) / (f32)D_0023A840.x37C);
            }
            break;
        }
        a = 0.0f;
        if (D_0023A840.x30 == 0) {
            a = 1.0f;
        } else if (D_0023A840.x34 % 3 == 2 && D_0023A840.x2C < (n = (D_0021E458 * 5 + 2) / 6)) {
            f32 num = D_0023A840.x2C - 1;
            f32 r = num / (f32)n;
            a = MAX(MIN(1.0f - r, 1.0f), 0.0f);
        } else if (D_0023A840.x34 % 3 == 0 && D_0023A840.x30 - (n = (D_0021E458 * 5 + 2) / 6) < D_0023A840.x2C) {
            f32 num = D_0023A840.x30 - D_0023A840.x2C - 1;
            f32 r = num / (f32)n;
            a = MAX(MIN(1.0f - r, 1.0f), 0.0f);
        }
        func_0044A2A0(0, 0, 0, (s32)(a * 255.0f));
        func_004493D8();
    } else {
        func_0044A2A0(0, 0, 0, (s32)(D_00222290 * 128.0f));
    }
}
