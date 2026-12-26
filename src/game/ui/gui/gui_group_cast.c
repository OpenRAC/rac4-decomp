#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_group_type;
// Return arg0 when its method at +0x14 of its +8 table accepts `gui_group_type`, else NULL.
void *gui_group_cast(void *arg0) {
    u8 *object = arg0;
    s32 r;

    if (object != NULL) {
        r = (*(s32 (**)(void *, s32))(*(u8 **)(object + 8) + 0x14))(arg0, gui_group_type);
        if (r != 0) {
            return arg0;
        }
    }
    return NULL;
}
