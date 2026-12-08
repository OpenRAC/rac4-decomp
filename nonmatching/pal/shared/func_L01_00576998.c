/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_L01_00573B60 declared (void *, void *, s32, f32, f32, s32).
 * src/overlays/shared/L01_00573B60.c defines it (void *, void *, s32, s32, f32, f32) (same EABI registers);
 * with that order $a3 is set before $f12/$f13 at four calls, BYTES 38/600 (12 words differ).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00576998 nonmatching/pal/shared/func_L01_00576998.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x26];
    u16 next;
    u16 f28;
    u8 flags;
    u8 pad2B[5];
} Entry30;

typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Slot10;

typedef struct {
    u8 data[0x20];
} Def20;

extern u16 D_24D120[];
extern Entry30 D_24F120[];
extern s32 D_00222D3C;
extern s32 D_00222D38;
extern Slot10 D_0024B1A0[];
extern Def20 D_0024B020;
extern Def20 D_0024B040;
extern Def20 D_0024B060;
extern Def20 D_0024B080;
extern Def20 D_0024B0A0;
extern Def20 D_0024B0C0;
extern u8 D_0024B0E0[];
extern s32 D_00222C50[2];
s32 D_0021E9C8 = 0;

extern int func_L01_00572020(u16 index, long flag);
extern s32 func_L01_00573B60(void *arg0, void *arg1, s32 arg2, f32 arg4, f32 arg5, s32 arg3);
extern void func_L01_005722C8(void *);
extern void func_L00_005CB580(void);

/* One-time setup: empty the hash buckets, chain the 0x800 entries, clear eight slots and register six definitions. */
s32 func_L01_00576998(void)
{
    s32 i;

    if (D_0021E9C8 != 0) {
        return 1;
    }
    for (i = 0; i < 0x1000; i++) {
        D_24D120[i] = 0x801;
    }
    D_00222D3C = 0x801;
    D_00222D38 = 0;
    for (i = 0; i < 0x800; i++) {
        if (!func_L01_00572020(i, 1)) {
            return 0;
        }
        D_24F120[i].f28 = i + 1;
        D_24F120[i].next = 0x801;
        D_24F120[i].flags |= 0x80;
    }
    D_24F120[0x7FF].f28 = 0x801;
    for (i = 0; i < 8; i++) {
        D_0024B1A0[i].f8 = i;
        D_0024B1A0[i].f0 = 0;
        D_0024B1A0[i].f6 = 0;
        D_0024B1A0[i].fC = 0xFFFF;
    }
    if (!func_L01_00573B60(&D_0024B020, D_00222C50, 0, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!func_L01_00573B60(&D_0024B040, D_00222C50, 1, 1.0f, 128.0f, 1)) {
        return 1;
    }
    if (!func_L01_00573B60(&D_0024B060, D_00222C50, 3, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!func_L01_00573B60(&D_0024B080, D_00222C50, 4, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!func_L01_00573B60(&D_0024B0A0, D_00222C50, 5, 0.0f, 1024.0f, 0)) {
        return 1;
    }
    if (!func_L01_00573B60(&D_0024B0C0, D_00222C50, 6, 0.0f, 1024.0f, 0)) {
        return 1;
    }
    func_L01_005722C8(D_0024B0E0);
    func_L00_005CB580();
    D_0021E9C8 = 1;
    return 1;
}
