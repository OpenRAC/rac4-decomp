/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C6100). */
typedef struct Type2 {
    u8 pad[0xD4];
    s32 fD4;
    s32 fD8;
} Type2;

extern void func_L00_00501F20(Type2 *);

void func_L00_00501F00(Type2 *s, s32 arg1) {
    if (s->fD4 == 0) {
        s->fD8 = arg1;
        s->fD4 = 3;
        func_L00_00501F20(s);
    }
}
