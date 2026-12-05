/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C47F8). */
/* OpenSSL ssl_update_cache (ssl_lib.c) */
typedef struct {
    char _p0[0x30];
    s32 f30;
    char _p34[0x40 - 0x34];
    s32 (*f40)(void *, void *);
    char _p44[0x54 - 0x44];
    s32 f54;
    char _p58[0x60 - 0x58];
    s32 f60;
} Ctx_004C47F8;
typedef struct {
    char _p0[0x44];
    s32 f44;
    char _p48[0x98 - 0x48];
    s32 f98;
} Sess_004C47F8;
typedef struct {
    char _p0[0x5C];
    s32 f5C;
    char _p60[0xB0 - 0x60];
    Sess_004C47F8 *fB0;
    char _pB4[0xDC - 0xB4];
    Ctx_004C47F8 *fDC;
} Type2;

extern char D_004ACB88[];
extern s32 func_L00_005076D0(Ctx_004C47F8 *, Sess_004C47F8 *);
extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern void func_L00_00507938();
extern void func_L00_00507AF0(Ctx_004C47F8 *, s32);

void func_L00_005005F8(Type2 *s, s32 mode) {
    s32 i;

    if (s->fB0->f44 == 0) {
        return;
    }
    if ((s->fDC->f30 & mode) && !s->f5C && func_L00_005076D0(s->fDC, s->fB0)
        && s->fDC->f40 != 0) {
        func_L00_004FAAF0(&s->fB0->f98, 1, 0xE, D_004ACB88, 0x71F);
        if (!s->fDC->f40(s, s->fB0)) {
            func_L00_00507938(s->fB0);
        }
    }
    i = s->fDC->f30;
    if (!(i & 0x80) && (i & mode) == mode) {
        if ((((mode & 1) ? s->fDC->f54 : s->fDC->f60) & 0xFF) == 0xFF) {
            func_L00_00507AF0(s->fDC, 1);
        }
    }
}
