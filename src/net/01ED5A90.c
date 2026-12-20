/* cflags: @ee296 -O2 -G0 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef void (*Cb)(s32, s32);
typedef struct { s32 f0; s32 f4; } Msg;
extern s32 D_00169CD4;
extern s16 D_00169CD8;
extern void func_01ED8338(void);
extern Cb func_01ED5B38(void);
extern s32 func_01ED5B48(void);

void func_01ED5A90(Msg *m) {
    if (m->f4 == 1) {
        D_00169CD4 = m->f0;
        if (D_00169CD8 == 1) {
            func_01ED8338();
        }
    } else {
        D_00169CD4 = m->f0;
    }
    if (func_01ED5B38() != 0) {
        s32 a = func_01ED5B48();
        func_01ED5B38()(D_00169CD4, a);
    }
}
