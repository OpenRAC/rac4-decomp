#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct __attribute__((packed)) Type1 { u64 f0; } Type1;
extern u8 *quad_colors;
extern u8 *quad_uvs;
/* Writes the same color for two vertices and two texture coordinates at the index, and returns
   the next free index. */
s32 trail_write_colors_uvs(s32 arg0, s32 index, s32 color, Type1 *uvs) {
    *(s32 *)(index * 4 + quad_colors) = color;
    *(s32 *)(index * 4 + quad_colors + 4) = color;
    *(Type1 *)(index * 8 + quad_uvs) = uvs[0];
    *(Type1 *)(index * 8 + quad_uvs + 8) = uvs[2];
    return index + 2;
}
