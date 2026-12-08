/* NTSC-U: SIZE ours 428 / disc 456.
 * The local record setup and menu globals differ. Retail consumes the return register of func_L00_00772480; its existing C declaration is void.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0077AFF0 nonmatching/l00_multiplayer_menu/func_L00_0077AFF0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0[0x64];
} Type1;

extern u8 *D_002233A4;
extern u8 D_172160[];
extern u8 D_1E0D78[];
extern s32 func_0015BC70(u8 *, s32);
extern void func_L00_0077AE40(s32 *, s32 *, s32 *, s32 *);
extern s32 func_L00_0077AF10(void);
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 func_L00_00772480(void *, s32, Type1 *);
extern s32 func_L00_0077AD38(s32);
extern void func_L00_0077AF20(s32, u8 *, s32);
extern f32 func_L00_0077AB98(s32);
extern void func_L00_0077B1B8(Type1 *, Type1 *, s32, f32);

/* Loads the menu records and returns their availability status. */
s32 func_L00_0077AFF0(void)
{
    Type1 a;
    Type1 b;
    s32 count = 0;
    s32 rows = 0;
    s32 slot = -1;
    s32 index = -1;
    u8 *state = D_172160;
    void *obj;
    s32 ok;
    s32 item;
    f32 value;

    if (*(s32 *)(state + 0x258) != 0) {
        return 1;
    }
    func_L00_0077AE40(&count, &rows, &slot, &index);
    if (func_L00_0077AF10() != 0) {
        obj = *(void **)(D_002233A4 + 0x50);
        ok = func_L00_00772630(obj, *(s32 *)(state + 0x34), 0, a.f0);
        if (state[0xB8] != 0 && state[0xFD] != 0) {
            func_L00_00772630(obj, *(s32 *)(state + 0xD8), 1, b.f0);
        }
        if (ok == 0) {
            return 3;
        }
        item = func_L00_0077AD38(*(s32 *)(D_1E0D78 + 8));
        func_L00_0077AF20(item, D_1E0D78 + 0x7E8, a.f0[item]);
        value = func_L00_0077AB98(slot);
        func_L00_0077B1B8(&a, &b, slot, value);
        func_0015BC70(D_172160 + 0x160, 1);
        ok = func_L00_00772480(obj, 0, &a);
        if (state[0xB8] != 0 && state[0xFD] != 0) {
            func_L00_00772480(obj, 1, &b);
        }
        return ok != 0 ? 2 : 3;
    }
    obj = *(void **)(D_002233A4 + 0x50);
    if (func_L00_00772630(obj, *(s32 *)(state + 0x34), 0, a.f0) == 0) {
        return 3;
    }
    a.f0[0xA] = 0;
    return func_L00_00772480(obj, 0, &a) != 0 ? 2 : 3;
}
