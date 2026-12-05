/* Not matching yet. BYTES 14/360 (6 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004F6780 nonmatching/pal/game/func_004F6780.c --diff
 */
#include "common.h"

typedef struct {
    u8 b[8];
} Type1;

typedef struct {
    s32 f0;
    Type1 f4;
    u8 padC[0x44 - 0xC];
    s8 f44[8];
} Type2;

extern Type2 D_00328990;
extern s8 D_00328994[];
extern char D_00220A40[];
extern void *memcpy(void *, const void *, unsigned int);
extern s8 D_00220A48[];
extern s32 D_001D3FC0[];
extern s32 D_001DFD74[];
extern s32 D_002212CC;

extern void func_004E8D80(s32, s32, s32, s32);
extern void func_004492A8(s32);
extern void func_004493D8(void);
extern void func_0011A518(void *, s32, s32);
extern u32 func_0011AB04(s8 *);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0044A540(int, int, int, int, u64);
extern void func_00456690(f32, f32, void *, u64, void *, s32, u64);
extern void func_00457EB8(void *a, int b, int c, int d, int e, int f, int g, int h, int i);

void func_004F6780(void)
{
    u8 buf[0x20];
    s8 *s;
    s32 len;
    Type2 *p = &D_00328990;

    func_004E8D80(p->f0, D_001DFD74[0], 0x200, 0x200);
    func_004492A8(1);
    memcpy(&p->f4, D_00220A40, 8);
    if ((D_002212CC & 3) == 0) {
        s = p->f44;
        if (func_0011AB04(s) < 6) {
            s[func_0011AB04(s)] = '.';
            s[func_0011AB04(s) + 1] = 0;
        } else {
            func_0011A518(s, 0, 7);
        }
    }
    func_0011D920(D_00328994, D_00220A48, D_00328994, D_00328994 + 0x40);
    func_00457EB8(buf, 0, D_001D3FC0[1], 0, D_001D3FC0[0], 0x14D, 0xE3, 0x10, 2);
    len = func_0011AB04(D_00328994);
    func_00456690(1.0f, 1.0f, buf, 0x80808080, D_00328994, len, 0x80000000);
    func_004493D8();
    func_0044A540(0x10E, 0x12C, 0x15E, 0x1D6, (s32)0x80000000);
}
