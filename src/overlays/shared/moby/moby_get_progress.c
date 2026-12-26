#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern f32 (**class_vtable_get(s16, s32, s32))(void *);
/* Returns the progress a moby reports through its class's interface 20, or -1 when it has none. */
f32 moby_get_progress(void *moby) {
    f32 (**interface)(void *);
    if (moby != NULL) {
        interface = class_vtable_get(*(s16 *)((u8 *)moby + 0xBC), 0x14, 8);
        if (interface != NULL) {
            return (*interface)(moby);
        }
    }
    return -1.0f;
}
