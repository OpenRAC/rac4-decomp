/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 D_002233A4[];
extern void func_L00_0076D1D0(u8 *list, u8 *node);
extern void func_L00_0076D320(u8 *node);

typedef struct T1 {
    s32 f0;
    u8 *f4;
} T1;

static inline u8 *func_L00_0076CC40_get(T1 *list, s32 i) {
    u8 *r = 0;
    if (i < list->f0) {
        r = list->f4 + i * 0xD8;
    }
    return r;
}

/* Walks the 0xD8-byte records: updates every one in one mode, otherwise releases each active one; returns 1 */
s32 func_L00_0076CC40(T1 *arg0) {
    s32 i;
    u8 *p;

    if (*(u8 *)(*(s32 *)(D_002233A4[0] + 0x64) + 0x11E) != 0) {
        for (i = 0; i < arg0->f0; i++) {
            func_L00_0076D320(func_L00_0076CC40_get(arg0, i));
        }
    } else {
        for (i = 0; i < arg0->f0; i++) {
            p = func_L00_0076CC40_get(arg0, i);
            if (*(s32 *)p != 0) {
                func_L00_0076D1D0((u8 *)arg0, p);
            }
        }
    }
    return 1;
}
