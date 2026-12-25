/* cflags: */
/* C from the PAL source src/pal/game/render/00449A88.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct Type2 {
    char pad0[0x20];
    u8 f20;
} Type2;

typedef struct Type3 {
    char pad0[0x8];
    s32 f8;
} Type3;

typedef struct Type1 {
    void (*f0)(Type2 *);
    Type2 *f4;
    struct Type1 *f8;
    Type3 *fC;
} Type1;

typedef struct {
    Type1 *f0;
} Type4;

extern Type1 *D_00221220;
u8 D_0021EB74 = 0;

/* Runs the callback of every node in the list, skipping nodes whose object is marked 0xFE or 0xFD. */
void func_00449448(Type4 *a0) {
    Type1 *n;
    Type2 *o;

    if (a0->f0 != D_00221220) {
        D_0021EB74 = 1;
    }
    a0->f0->fC->f8 = 0;
    for (n = a0->f0; n != 0; n = n->f8) {
        o = n->f4;
        if (o != 0) {
            if (o->f20 == 0xFE) {
                continue;
            }
            if (o->f20 == 0xFD) {
                continue;
            }
        }
        n->f0(o);
    }
    D_0021EB74 = 0;
}
