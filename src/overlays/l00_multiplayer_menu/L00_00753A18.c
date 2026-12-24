#include "common.h"

typedef struct {
    u8 pad0[0x40];
    u8 mask;
    u8 pad41[0x1E0 - 0x41];
} Rec;

extern s32 func_0011AB04(u8 *);
extern u8 *func_0011A9EC(u8 *, u8 *);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_00753118(void *, u32, s32);
extern void func_L00_0077BB10(s32, u8 *);
extern u8 *D_00220D14;
extern u8 *D_0021DDCC;
extern u8 *D_002233A4;
extern u8 D_003DB04D[];
extern Rec D_003DB030[];
extern u32 D_004EC530[];
extern s32 D_004EC548[];
extern s32 D_004EC560[];
extern s32 D_004EC578[];
s32 D_002213B8 = 0;

void func_L00_00753A18(u8 *arg0) {
    u8 buf[0x20];
    s32 len;
    s32 hash;
    s32 i;
    s32 j;
    s32 *ids;
    u32 v;
    s32 sh;
    s32 flags;
    s32 bit;
    u8 *ctx;
    s32 t;
    Rec *rec;
    u32 nib;
    s32 full;

    len = func_0011AB04(D_003DB04D + D_002213B8 * 0x1E0);
    if (len == 0) {
        return;
    }
    hash = 0;
    func_0011A9EC(buf, D_003DB04D + D_002213B8 * 0x1E0);
    func_L00_0077BB10(*(s32 *)(D_002233A4 + 0x68), buf);
    for (j = 0; j < len; j++) {
        hash += buf[j] * (j + 1);
    }
    ids = (s32 *)(arg0 + 0x26C);
    nib = 0xF;
    full = 8;
    for (i = 0; i < 5; i++) {
        v = hash * D_004EC548[i];
        if (ids[i] >= 0) {
            sh = ids[i] * 4;
            bit = func_L00_00753118(arg0, (v & (nib << sh)) >> sh, 0);
            flags = *(s32 *)(D_0021DDCC + 0x1C4);
            if (flags & bit) {
                if (++ids[i] == full) {
                    ctx = D_00220D14;
                    t = func_0045E038(D_004EC578[i]);
                    func_L00_00719A28(ctx, t, func_0045E038(0x3431), 4, 0, 0, 0, 0.6f);
                    rec = &D_003DB030[D_002213B8];
                    rec->mask |= D_004EC530[i];
                    ((void (*)(u8 *, s32))(*(void **)(*(u8 **)(*(u8 **)(arg0 + 0xD8) + 0x58) + 0xD0)))(*(u8 **)(arg0 + 0xD8), D_004EC560[i]);
                    ((void (*)(u8 *, s32))(*(void **)(*(u8 **)(*(u8 **)(arg0 + 0xD8) + 0x58) + 0xA4)))(*(u8 **)(arg0 + 0xD8), D_004EC560[i]);
                    ids[i] = -2;
                }
            } else if (flags & 0xF000) {
                ids[i] = -1;
            }
        }
    }
}
