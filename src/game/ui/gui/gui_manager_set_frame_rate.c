#include "common.h"
#include "names/game.h"

/* Stores the manager's frame rate byte when it is below 61; returns 1 if stored. */
s32 gui_manager_set_frame_rate(u8 *manager, u32 frame_rate) {
    s32 stored;

    stored = 0;
    if (frame_rate < 0x3DU) {
        stored = 1;
        *(u8 *)(*(u8 **)(manager + 4) + 0x84) = frame_rate;
    }
    return stored;
}
