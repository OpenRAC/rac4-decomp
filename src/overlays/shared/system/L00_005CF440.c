/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/system/L00_005D1AE0.c, with the US names. */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad00[0x14];
    u16 *f14;
    u8 pad18[4];
    s32 use_tfrag_remap;
} ChunkState;

extern ChunkState chunk_state;
extern u8 *tfrags;
extern s32 tfrag_count;

/* Sets the s16 at 0x3A of every 0x40-byte entry of `tfrags` to 0x7F80, or remaps it through the table `chunk_state`.f14 when `chunk_state`.f1C is set. */
void func_L00_005CF440(void)
{
    s32 i;
    s32 j;

    if (chunk_state.use_tfrag_remap == 0) {
        for (i = 0; i < tfrag_count; i++) {
            *(s16 *)(tfrags + i * 0x40 + 0x3A) = 0x7F80;
        }
    } else {
        for (j = 0; j < tfrag_count; j++) {
            *(s16 *)(tfrags + j * 0x40 + 0x3A) = chunk_state.f14[*(s16 *)(tfrags + j * 0x40 + 0x3A)];
        }
    }
}
