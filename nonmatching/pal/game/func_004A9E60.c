/* Not matching yet. BYTES 28/428 (10 words differ).
 * Differing instruction offsets include 0x68, 0x6C, 0x70, 0x98 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004A9E60 nonmatching/pal/game/func_004A9E60.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x8C];
    s32 f8C;
    u8 pad90[0xB8 - 0x90];
} Type1;

typedef struct {
    u8 pad0[0x26E4];
    s32 h;
} Type2;

extern s32 func_00499728(s32 kind);
extern s32 func_004A2798(s32 *arg0, s32 arg1);
extern void func_004A9888(s32 slot, s32 kind);
extern void func_00506000(s32, s32);
extern void func_005063C0(s32, s32);
extern s32 func_00506BB8(void);
extern void *func_00511CC0(s32 arg0);
extern s32 func_00548FE0(s32 arg0);
extern s32 func_0054A308();
extern s32 func_0054BD48(s32, s32);

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_003D17D0[];
extern s32 D_003D1810[];
extern s32 D_00221750;
extern Type1 D_00308208[];

void func_004A9E60(void) {
    s32 i = 0;
    s32 index = func_00506BB8();
    Type1 *p = &D_00308208[index];
    Type2 *obj = func_00511CC0(index);
    s32 *a = (s32 *)((u8 *)D_003D1810 + (p->f8C << 5));
    s32 *b = D_003D17D0;

    do {
        if (*a != 0 && (u8)func_0054A308(obj->h, *a) &&
            (D_0021EE54 != 0 || D_0021EE58 != 0 || func_00548FE0(i) == 0)) {
            s32 n = func_0054BD48(obj->h, *a);
            s32 h;
            func_00506000(func_004A2798(&D_00221750, *b + 0x18), n > 0);
            h = func_004A2798(&D_00221750, *b + 0x18);
            func_005063C0(h, func_00499728(n));
            func_004A9888(func_004A2798(&D_00221750, *b + 0xF), *a);
        } else {
            func_00506000(func_004A2798(&D_00221750, *b + 0x18), 0);
            func_004A9888(func_004A2798(&D_00221750, *b + 0xF), 0);
        }
        i++;
        b++;
        a++;
    } while (i < 8);
}
