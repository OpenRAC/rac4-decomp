/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad0[0xAC];
    void *fAC;
    u8 padB0[0x30C8 - 0xB0];
    s32 f30C8;
    s32 f30CC;
} Type1;

extern void func_01EED528(s32);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char *func_01F0A0AC(s32, char *);
extern s32 func_01F088D0(void *, char *, s32, s32, char *);
extern char D_0019C480[];

/* Starts the module if it is not ready (returns 0), else calls func_01F088D0 with the lookup result for a, or a itself. */
s32 func_01EEF178(Type1 *o, char *a, char *b) {
    char *s;

    if (a == 0) {
        func_01F0C090(D_0019C480, 0x427);
    }
    if (o->f30CC == 0) {
        func_01EED528(0x1F);
        if (o->f30CC == 0) {
            func_01F0C090(D_0019C480, 0x42B);
        }
        return 0;
    }
    s = func_01F0A0AC(o->f30C8, a);
    if (s != 0) {
        return func_01F088D0(o->fAC, s, 0, 0, b);
    }
    return func_01F088D0(o->fAC, a, 0, 0, b);
}
