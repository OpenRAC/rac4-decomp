/* cflags: -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 camera_scene_is_running();
extern u8 *level_camera_records_short;
extern u8 *view_camera_active_record[];

/* Return whether the entry's object passes the check and its value at +0x14 is at least 2. */
s32 camera_scene_is_showing(s32 arg0) {
    u8 *entry;
    s16 *p;

    if (*(s16 *)(view_camera_active_record[0] + 0x86) == 0x13) {
        entry = *(u8 **)&level_camera_records_short[(arg0 << 5) + 0x1C];
        p = (s16 *)(*(u8 **)(*(u8 **)(entry + 4) + 0x70) + 0x40);
        if (camera_scene_is_running(arg0, *(u8 **)(entry + 4)) != 0) {
            if (p[10] >= 2) {
                return 1;
            }
        }
    }
    return 0;
}
