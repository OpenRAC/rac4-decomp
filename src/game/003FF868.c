/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7018 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct S {
    u8 pad0[0x14];
    u8 state[0x14];
    void *tag;
    struct S *self;
} S;

extern u8 D_003CCEC0[];

/* Checks a crypto object made by crypto_obj_new: its self pointer at +0x2C points at itself and its tag at +0x28 is D_003CCEC0. A null pointer passes. Returns 0 if valid, otherwise 0x212. */
s32 func_003FF868(void *obj)
{
    s32 err;

    if (obj == 0) {
        return 0;
    }
    if (((S *)obj)->self != obj || ((S *)obj)->tag != D_003CCEC0) {
        err = 0x212;
    } else {
        err = 0;
    }
    return err;
}
