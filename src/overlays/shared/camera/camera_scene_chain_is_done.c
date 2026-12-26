/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *level_camera_records_short;

// Walks the parent chain of object arg0 and reports whether its flags are set.
s32 camera_scene_chain_is_done(s32 arg0) {
    u8 *obj;
    s32 next;
    s32 r;
    s32 flagged;

    obj = *(u8 **)(level_camera_records_short + arg0 * 0x20 + 0x1C);
    next = *(s32 *)(obj + 0xDC);
    if (next >= 0) {
        r = 0;
        if (camera_scene_chain_is_done(next) != 0) {
            if (obj[0x104] != 0) {
                r = obj[0x106] != 0;
            }
        }
        return r;
    }
    flagged = 0;
    if (obj[0x104] != 0) {
        flagged = obj[0x106] != 0;
    }
    return flagged;
}
