#include "common.h"
#include "names/game.h"

/* Returns the manager's frame rate byte (+0x84 of its data), probably frames per second. */
u8 gui_manager_get_frame_rate(u8 *manager) {
    return *(u8 *)(*(u8 **)(manager + 4) + 0x84);
}
