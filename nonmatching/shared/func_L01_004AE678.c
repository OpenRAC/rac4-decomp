/* Not matching yet: BYTES 4/344 (tools/try_func.py func_L01_004AE678 --diff). Not part of the build. */
#include "common.h"

extern s32 func_L00_005DCA40(void *);
extern s32 func_L00_005E6058(void *, s32, s32);
extern void func_L01_00591BD8(void *, s32, s32);
extern u8 *D_003660F8[];

void func_L01_004AE678(u8 *object) {
    u8 state;
    f32 *f;

    state = *(u8 *)(object + 0x20);
    f = *(f32 **)(object + 0xAC);

    switch (state) {
    case 0:
        *(u8 *)(object + 0x30) = 0xFF;
        if (f[0] < 0.0f) f[0] = 0.0f;
        func_L01_00591BD8(object, 1, -1);
        return;
    case 1: {
        s32 sentinel = -1;
        u8 **ptr = D_003660F8;
        u8 *obj = ptr[0];
        s32 i = 9;
        do {
            if (obj != 0) {
                s32 found = 0;
                f32 limit = f[0];
                f32 value = *(f32 *)(obj + 0xA8);
                if (limit > value) {
                    s32 a1 = *(s32 *)((u8 *)f + 4);
                    if (a1 != sentinel) {
                        if (func_L00_005E6058(obj + 0xA0, a1, 0) == 0)
                            goto next;
                    }
                    found = 1;
                }
            next:
                if (found & 0xFF) {
                    if (func_L00_005DCA40(obj) != 0) {
                        (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(obj + 0x14) + 0x3C))(obj, 0x92, 1, 0, 1);
                    } else {
                        (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(obj + 0x14) + 0x3C))(obj, 0x92, 1, 0, 1);
                    }
                }
            }
            ptr++;
            i--;
            obj = *ptr;
        } while (i >= 0);
        break;
    }
    }
}
