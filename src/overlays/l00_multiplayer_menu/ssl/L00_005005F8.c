/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004C47F8 */

extern char D_004ACB88[];
extern s32 SSL_CTX_add_session(void *, void *);
extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern void func_L00_00507938(void *);
extern void func_L00_00507AF0(void *, s32);

typedef struct {
    char pad0[0x30];
    s32 f30;
    char pad34[0x40 - 0x34];
    s32 (*f40)(void *, void *);
    char pad44[0x54 - 0x44];
    s32 f54;
    char pad58[0x60 - 0x58];
    s32 f60;
} Type1;

typedef struct {
    char pad0[0x44];
    s32 f44;
    char pad48[0x98 - 0x48];
    s32 f98;
} Type2;

typedef struct {
    char pad0[0x5C];
    s32 f5C;
    char pad60[0xB0 - 0x60];
    Type2 *fB0;
    char padB4[0xDC - 0xB4];
    Type1 *fDC;
} Type3;

/* Updates the session cache and checks whether to flush it. */
void func_L00_005005F8(Type3 *arg0, s32 arg1) {
    s32 flags;

    if (arg0->fB0->f44 == 0) {
        return;
    }
    if ((arg0->fDC->f30 & arg1) && !arg0->f5C
        && SSL_CTX_add_session(arg0->fDC, arg0->fB0)
        && arg0->fDC->f40 != 0) {
        func_L00_004FAAF0(&arg0->fB0->f98, 1, 0xE, D_004ACB88, 0x71F);
        if (!arg0->fDC->f40(arg0, arg0->fB0)) {
            func_L00_00507938(arg0->fB0);
        }
    }
    flags = arg0->fDC->f30;
    if (!(flags & 0x80) && (flags & arg1) == arg1) {
        if ((((arg1 & 1) ? arg0->fDC->f54 : arg0->fDC->f60) & 0xFF) == 0xFF) {
            func_L00_00507AF0(arg0->fDC, 1);
        }
    }
}
