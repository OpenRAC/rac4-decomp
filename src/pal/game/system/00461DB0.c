#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct SpritePack {
    s32 count;
    s32 pad4;
    s32 data_offset;
    s32 data_size;
    s32 offsets[1];
} SpritePack;

typedef struct SpriteCoord {
    s32 u;
    s32 v;
} SpriteCoord;

extern u8 D_00270C70[];
extern u8 *D_00270A18[];
extern SpriteCoord D_002703C0[];
extern s32 D_002215F4;
extern void copy_aligned(void *, const void *, s32);

/* Rebases the sprite offsets of pack onto D_00270C70, copies its data there, then fills n (u, v) pairs
 * from src: u = ((base + x) << 4) + y, v = ((base + z) << 4) + floor(log2(w)). */
void func_00461DB0(SpritePack *pack, s32 base, s32 *src, s32 n)
{
    s32 *offs = pack->offsets;
    s32 count = pack->count;
    s32 data = pack->data_offset;
    s32 size = pack->data_size;
    s32 i;

    for (i = 0; i < count; i++, offs++) {
        if (*offs == 0) {
            D_00270A18[i] = D_00270C70;
        } else {
            D_00270A18[i] = (u8 *)(*offs - (data - (s32)D_00270C70));
        }
    }
    copy_aligned(D_00270C70, (u8 *)pack + data, size);
    for (D_002215F4 = 0; D_002215F4 < n; D_002215F4++) {
        s32 x = *src++;
        s32 y = *src++;
        s32 z = *src++;
        s32 w = *src++;

        D_002703C0[D_002215F4].u = ((base + x) << 4) + y;
        {
            s32 lw = 30 - plzcw_asm(w);
            D_002703C0[D_002215F4].v = ((base + z) << 4) + lw;
        }
    }
}
