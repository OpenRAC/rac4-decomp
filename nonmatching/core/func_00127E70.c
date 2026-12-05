/* Not matching yet: SIZE ours 392 / retail 404 (tools/try_func.py func_00127E70 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
} Ring;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 *f14;
    Ring *f18;
} Obj;

extern char D_00192DA8[];
extern char D_00192DD0[];
extern char D_00192DE8[];
extern char D_00192E00[];
extern s32 func_00127D20(s32, s32, u16);
extern s32 func_00127D58(s32, s32, u16);
extern void func_00127DF0(Ring *);
extern void func_00129570(const char *, ...);

void func_00127E70(s32 arg0, s32 arg1, Obj *s) {
    s32 ret;
    s32 i;
    u16 *lenp;

    switch (arg0) {
    case 1:
    case 2:
        if (arg1 != 0) {
            if ((u32)(s->f8 + arg1) >= 0x141U) {
                func_00129570(D_00192DA8);
            }
            ret = func_00127D20(s->f0, (s32)(s->f14 + s->f8), arg1 & 0xFFFF);
            if (ret < 0) {
                func_00129570(D_00192DD0);
            }
            s->f8 += ret;
        } else {
            lenp = (u16 *)s->f14;
            for (i = 0xC; i < (s32)*lenp; i++) {
                *s->f18->wr = ((u8 *)s->f14)[i];
                func_00127DF0(s->f18);
            }
            s->f8 = 0;
        }
        break;
    case 3:
        ret = func_00127D58(s->f0, s->f10, s->f4 & 0xFFFF);
        if (ret >= 0) {
            s->f10 += ret;
            s->f4 -= ret;
        } else {
            func_00129570(D_00192DE8, ret);
            goto L;
        }
        break;
    case 4:
        if (s->f4 != 0) {
            func_00129570(D_00192E00, s->f4);
        }
L:
        s->fC = 0;
        break;
    }
}
