#include "common.h"
#include "names/game.h"

/* Builds a 256-entry palette with a bit-swapped index from a byte table, then calls the uploader. */
extern void func_00126E20(s32);
extern s32 D_00329300[];

s32 D_00220A1C = 0;

/* Turns 256 byte values into a palette of inverted, halved alpha in the hardware's swizzled
   entry order, alternating between two buffers. */
void palette_build_inverse_alpha(u8 *values) {
    s32 i;
    s32 entry_index;
    s32 *entry;
    s32 palette;
    s32 buffer_index;

    buffer_index = D_00220A1C ^ 1;
    D_00220A1C = buffer_index;
    palette = (s32)((u8 *)D_00329300 + (buffer_index << 10));
    for (i = 0; i < 0x100; i++) {
        entry_index = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        entry = (s32 *)((entry_index << 2) + palette);
        *entry = ((0xFF - values[i]) >> 1) << 24;
    }
    func_00126E20(0);
}
