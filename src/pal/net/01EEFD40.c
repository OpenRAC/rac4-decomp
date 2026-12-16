/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_registry.h"

typedef struct {
    u8 pad0[0x8B7C];
    s32 f8B7C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
    u8 padB0[0x30C8 - 0xB0];
    RegistryEntry *f30C8;
    s32 f30CC;
} Type1;

extern void func_01EED528(s32);
extern void func_01F0C090(char *arg0, s32 arg1);
extern void func_01F086EC__pal(Type2 *);
extern void func_01F0A16C(RegistryEntry *, char *, s32, char *, s32);
extern void func_01EEF178(Type1 *, char *, char *);
extern char D_0019C480[];

/* Starts the module if needed, then polls the connection and hands over two received strings. */
s32 func_01EEFD40(Type1 *o) {
    char a[0x101];
    char b[0x101];

    if (o->f30CC == 0) {
        func_01EED528(0x1F);
        if (o->f30CC == 0) {
            func_01F0C090(D_0019C480, 0x753);
        }
        return 0;
    }
    if (o->fAC != 0) {
        func_01F086EC__pal(o->fAC);
        if (o->fAC->f8B7C == 0 && func_01F0A2A0(o->f30C8) != 0) {
            func_01F0A16C(o->f30C8, a, 0x101, b, 0x101);
            func_01EEF178(o, a, b);
        }
    }
    return 1;
}
