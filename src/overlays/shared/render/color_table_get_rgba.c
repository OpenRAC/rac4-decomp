#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 a; u8 b; u8 c; } Ent;
extern Ent color_table_entries[];
/* Returns entry `index` of a three-byte color table as a packed 32-bit color with alpha 0x80. */
s32 color_table_get_rgba(s32 index) {
    return (((color_table_entries[index].c << 16) | 0x80000000) | (color_table_entries[index].b << 8)) | color_table_entries[index].a;
}
