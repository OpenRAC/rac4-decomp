/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* US donor: src/overlays/l00_multiplayer_menu/L00_0050CAE0.c (685e3d9f). */
typedef union {
    struct {
        u32 f0 : 8;
        u32 f8 : 8;
        u32 f10 : 8;
        u32 f18 : 8;
    } fields;
    u32 word;
} Type1;

extern s32 func_003F5440(u8 *output);
extern void func_L00_00559850(u32 seed);

s32 func_L00_005598D0(void) {
    u8 output[8];
    Type1 seed;
    func_003F5440(output);
    seed.fields.f0 = output[5];
    seed.fields.f8 = output[3];
    seed.fields.f10 = output[2];
    seed.fields.f18 = output[1];
    func_L00_00559850(seed.word);
    return 0;
}
