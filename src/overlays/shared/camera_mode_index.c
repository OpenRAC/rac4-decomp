#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 id; u8 rest[0x10]; } CameraModeEntry;
extern CameraModeEntry camera_mode_table[];

/* Index of the first 0x14-byte entry of `camera_mode_table` whose id is -1 or the given id. */
s32 camera_mode_index(s32 id) {
    s32 i;
    for (i = 0; camera_mode_table[i].id != -1 && camera_mode_table[i].id != id; i++) {
    }
    return i;
}
