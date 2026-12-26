/* Adapted from the exact PAL src/pal/game/system/fx_textures_init.c, with the NTSC-U sprite state bindings. */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u64 f0;
    s16 f8;
    s16 fA;
    u8 width_log2;
    u8 height_log2;
    s16 pixel_format;
} FxTexture;

extern FxTexture texture_cache_entries[];
extern s32 D_00221208;

/* Fills one 16-byte record per input quadruple: scaled origin, kind (0x14 when the size is negative) and log2 of the sizes. */
void fx_textures_init(s32 *src, s32 count)
{
    FxTexture *p = texture_cache_entries;
    s32 x, y, w, h;

    for (D_00221208 = 0; D_00221208 < count; D_00221208++, p++) {
        x = *src++;
        y = *src++;
        w = *src++;
        h = *src++;
        p->fA = x >> 6;
        p->f8 = y >> 6;
        p->pixel_format = 0x13;
        if (w < 0) {
            p->pixel_format = 0x14;
            w = abs_asm(w);
            h = abs_asm(h);
        }
        p->width_log2 = 30 - plzcw_asm(w);
        p->height_log2 = 30 - plzcw_asm(h);
        p->f0 = 0;
    }
}
