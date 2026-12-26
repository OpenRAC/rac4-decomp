#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 magic;
    s32 f4;
    s32 width;
    s32 height;
    s32 format;
} PifHeader;

typedef struct {
    u8 *palette;
    u8 *pixels;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 palette_size;
    s32 f18[12];
    s32 f48;
    s32 width_log2;
    s32 height_log2;
} PifTextureInfo;

typedef struct {
    u8 *palette;
    u8 f4;
    u8 format;
    s16 clut_address;
    u8 *pixels;
    u8 width_log2;
    u8 height_log2;
    s16 texture_address;
} TextureUpload;

extern u64 D_002214C0;
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern TextureUpload texture_upload_queue[];

/* Checks a "PIF2" image header, reserves its texture and palette in GS memory and returns its TEX0 word. */
u64 pif_texture_register(PifHeader *h)
{
    PifTextureInfo s;
    s32 fmt;
    s32 bad;
    s32 old;
    s32 cbp;
    s32 tbp;
    s32 size;
    s32 tbw;
    s32 n;
    u64 tex0;

    fmt = h->format & 0x7F;
    s.palette_size = (fmt == 0x14) ? 0x40 : 0x400;
    s.palette = (u8 *)h + 0x20;
    s.width_log2 = 30 - plzcw_asm(h->width);
    s.height_log2 = 30 - plzcw_asm(h->height);
    s.pixels = (u8 *)h + 0x20 + s.palette_size;
    bad = 0;
    if (h->magic != 0x50494632 || !(fmt >= 0x13 && fmt <= 0x14) || !(s.width_log2 >= 3 && s.width_log2 <= 9)
        || !(s.height_log2 >= 3 && s.height_log2 <= 9)) {
        bad = 1;
    }
    if (bad) {
        return D_002214C0;
    }
    old = vram_alloc_ptr;
    cbp = old >> 8;
    if (fmt == 0x14) {
        vram_alloc_ptr = old + 0x100;
    } else {
        vram_alloc_ptr = old + 0x400;
    }
    tbp = vram_alloc_ptr >> 8;
    if (s.width_log2 == s.height_log2) {
        size = 1 << (s.height_log2 * 2);
    } else {
        size = 1 << (((s.width_log2 > 5) ? s.width_log2 : 6) + ((s.height_log2 > 5) ? s.height_log2 : 6));
    }
    if (fmt == 0x14) {
        size >>= 1;
    }
    vram_alloc_ptr += size;
    tbw = s.width_log2 - 6;
    if (tbw < 0) {
        tbw = 0;
    }
    tbw = 1 << tbw;
    tex0 = tbp | ((u64)tbw << 14) | ((u64)fmt << 20) | ((u64)s.width_log2 << 26)
         | ((u64)s.height_log2 << 30) | ((u64)1 << 34) | ((u64)cbp << 37) | ((u64)4 << 61);
    n = texture_upload_count;
    if (n < 64) {
        texture_upload_queue[n].palette = s.palette;
        texture_upload_queue[n].f4 = 0;
        texture_upload_queue[n].format = h->format;
        texture_upload_queue[n].clut_address = cbp;
        texture_upload_queue[n].pixels = s.pixels;
        texture_upload_queue[n].width_log2 = s.width_log2;
        texture_upload_queue[n].height_log2 = s.height_log2;
        texture_upload_queue[n].texture_address = tbp;
        texture_upload_count = n + 1;
    }
    return tex0;
}
