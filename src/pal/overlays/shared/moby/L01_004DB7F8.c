/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
typedef f32 (*Callback)(void *);
#include "pal/l01_0046DD08.h"
/* Returns the progress a moby reports through its class's interface 20, or -1 when it has none. */
f32 func_L01_004DB7F8(void *moby) {
    Callback *entry;
    if (moby != 0) {
        entry = class_vtable_get(*(s16 *)((u8 *)moby + 0xBC), 20, 8);
        if (entry != 0) return (*entry)(moby);
    }
    return -1.0f;
}
