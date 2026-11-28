/* Not matching yet: SIZE ours 384 / retail 408 (tools/try_func.py func_L01_005A2F40 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    void *(*f0)(void *);
    s32 f4;
} ActionCallback;

extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L00_005E6560();
extern f32 func_L01_005A21A8(void *owner, s32 id);
extern u8 *D_222D14;
extern s32 D_222D60;
extern u16 *D_28BFE0[];

s32 func_L01_005A2F40(void *arg0, void *arg1) {
    ActionCallback *cb;
    void *(*fn)(void *);
    u8 *e;
    u16 *p;
    u8 *obj;
    f32 d;

    cb = func_L00_005DEBD0(*(s16 *)((u8 *)arg0 + 0xBC), 0xE, 0x1C);
    if (cb != 0) {
        fn = cb->f0;
        if (fn != 0) {
            e = fn(arg0);
            if (e != 0) {
                s32 v = *(s32 *)(e + 0x3C);
                if (v == -1 || func_L00_005E6560(D_222D14 + (v << 8)) != 0) {
                    if (*(s32 *)(e + 0x40) != -1) {
                        p = D_28BFE0[*(s32 *)(e + 0x40)];
                        for (;;) {
                            if ((*(s32 *)(e + 0x40) & 0xFF) == 0xFF || D_222D60 < *(s32 *)(e + 0x40) || p == 0) {
                                break;
                            }
                            if ((s16)p[-1] < 0 && p != D_28BFE0[*(s32 *)(e + 0x40)]) {
                                break;
                            }
                            obj = D_222D14 + ((*p & 0x7FFF) << 8);
                            if (obj == 0) {
                                break;
                            }
                            p += 1;
                            if (func_L00_005E6560(obj, *(s32 *)(e + 0x40)) == 0) {
                                return 0;
                            }
                        }
                    }
                } else {
                    return 0;
                }
            }
        }
    }
    d = func_L01_005A21A8(arg0, *(s32 *)((u8 *)arg1 + 0x10));
    if (*(s16 *)((u8 *)arg1 + 0x16) == 2) {
        return d > *(f32 *)((u8 *)arg1 + 0x4C) ? 1 : 0;
    }
    return d > *(f32 *)((u8 *)arg1 + 0x48) ? 1 : 0;
}
