/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0x24];
    void (*f24)(s32, s32, u8 *);
} Type1;

typedef struct Type2 {
    u8 f0[2];
    u8 f2[0x40];
} Type2;

extern Type1 *D_00168220;

/* Copies the 0x42-byte message and hands its 0x40-byte payload to the callback, if one is set. */
s32 func_01EBCD70__pal(s32 arg0, s32 arg1, Type2 *message) {
    Type2 msg;

    if (D_00168220 != 0) {
        msg = *message;
        D_00168220->f24(-1, 0, msg.f2);
    }
    return 0;
}
