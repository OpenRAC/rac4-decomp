/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    u8 pad0[0x24];
    void (*f24)(s32, s32, u8 *);
} Type1;

typedef struct Type2 {
    u8 f0[2];
    u8 f2[0x40];
} Type2;

extern Type1 *net_callbacks_pal;

/* Copies the 0x42-byte message and hands its 0x40-byte payload to the callback, if one is set. */
s32 func_01EBCD70__pal(s32 arg0, s32 arg1, Type2 *message) {
    Type2 msg;

    if (net_callbacks_pal != 0) {
        msg = *message;
        net_callbacks_pal->f24(-1, 0, msg.f2);
    }
    return 0;
}
