#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 grind_path_count;
extern s32 grind_path_data;
extern s32 D_00275440[];

/* Copies block, patches position, then fills relocation table */
void level_grind_paths_load(s32 *p, s32 *position) {
    s32 size;
    u8 *src;
    s32 i;
    s32 *q;
    grind_path_count = p[0];
    size = p[2];
    src = (u8 *)p + p[1];
    grind_path_data = *position;
    *position = (*position + size + 0x3F) & 0xFFFFFFC0;
    p += 4;
    if (size != 0) {
        func_L00_005BCCA8(grind_path_data, src, size);
    }
    for (i = 0; i < grind_path_count; i++) {
        q = (s32 *)(grind_path_data + *p++);
        D_00275440[i] = (s32)q;
        q[1] = 0;
    }
}
