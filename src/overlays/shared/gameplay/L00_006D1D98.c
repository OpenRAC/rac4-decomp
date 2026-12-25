/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x14];
    f32 f14;
    u8 pad18[0x18];
    s32 f30;
    u8 pad34[4];
    s32 f38;
} Type1;

extern void func_L00_006D1E38();
extern Type1 D_171B40[];

// Update the player's progress ratio from the shared timer and latch the flag once it completes.
void func_L00_006D1D98(u8 *player) {
    Type1 *s = D_171B40;
    f32 t;

    if (s->f38 == 0) {
        func_L00_006D1E38(player);
    }
    t = s->f14 - (f32)s->f30;
    *(f32 *)(player + 0x2FBC) = t / (f32)s->f38;
    if (player[0x2FB8] != 0) {
        *(f32 *)(player + 0x2FBC) = 1.0f;
    }
    if ((f32)s->f38 <= t) {
        player[0x2FB8] = 1;
    }
}
