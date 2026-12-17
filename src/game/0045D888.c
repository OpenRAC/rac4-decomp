/* cflags: */
/* C from the PAL source src/pal/game/0045E0A0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    int f0, f4, f8, fC, f10, f14, f18;
    unsigned int f1C;
    short f20, f22, f24;
    unsigned char f26, f27;
} State;
typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; s16 f8; char _pA[0xE]; } Entry;
extern State D_0023F280[];
extern Entry D_0023F2A8[];
extern s32 D_00222010[2];
extern s32 func_004FE948(void *, s32, s32, s32);

/* Tells whether id is the current one or is held by one of the queued slots of the 16-entry ring after its head. */
s32 func_0045D888(s16 id)
{
    s32 i;
    s32 next;
    Entry *e;

    if (D_0023F280[0].f8 == id) {
        return 1;
    }
    for (i = 0; i < D_0023F2A8[0].f4; i = next) {
        next = i + 1;
        e = &D_0023F2A8[func_004FE948(D_00222010, D_0023F2A8[0].f0 + next, 0, 0xF)];
        if (e->f8 == id) {
            return 1;
        }
    }
    return 0;
}
