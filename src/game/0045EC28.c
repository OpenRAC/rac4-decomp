#include "common.h"
#include "names/resident_data.h"

typedef struct { s32 addr; u16 base; u8 w; u8 h; } HudTextureEntry;
typedef struct { s32 data; u8 f4; u8 psm; u16 f6; s32 clut; u8 tw; u8 th; u16 fE; } HudTextureUpload;
typedef struct {
    u8 pad00[0x14];
    s16 *frameRefs;
    HudTextureEntry *images;
    HudTextureEntry *palettes;
} HudTables;

extern HudTables D_0023F430;
extern HudTextureUpload D_00237940[];
typedef struct { s32 n; } Count;
extern Count D_00221204;
typedef struct { s32 v; } Cursor;
extern Cursor vram_alloc_ptr;
extern s32 D_001DFCF4[];

/* Returns the GS TEX0 value for a HUD texture, giving it video memory and queueing its upload first. */
unsigned long func_0045EC28(s32 texture) {
    s16 *pair = (s16 *)((texture << 2) + (s32)D_0023F430.frameRefs);
    HudTextureEntry *palette = D_0023F430.palettes + pair[0];
    HudTextureEntry *image = D_0023F430.images + pair[1];
    s32 queued = 0;
    s32 buffer_width, psm;
    unsigned long tex0, palette_bits;
    if (!palette->base || !image->base) {
        HudTextureUpload *upload = D_00237940 + D_00221204.n;
        upload->data = palette->addr;
        upload->psm = 0x13;
        upload->f4 = 0;
        upload->f6 = 0x3FF0;
        D_00237940[D_00221204.n].clut = palette->addr;
        upload->tw = 5;
        upload->th = 5;
        upload->fE = 0x3FF0;
    }
    if (!palette->base) {
        palette->base = vram_alloc_ptr.v >> 8;
        vram_alloc_ptr.v = vram_alloc_ptr.v + 0x400;
        if (D_00221204.n < 64) {
            HudTextureUpload *upload = D_00237940 + D_00221204.n;
            queued = 1;
            upload->data = palette->addr;
            upload->psm = 0x13;
            upload->f4 = 0;
            upload->f6 = palette->base;
        }
    }
    if (!image->base) {
        u8 log2_size;
        image->base = vram_alloc_ptr.v >> 8;
        log2_size = image->w < image->h ? image->h : image->w;
        vram_alloc_ptr.v = vram_alloc_ptr.v + (1 << (log2_size * 2));
        if (D_00221204.n < 64) {
            HudTextureUpload *upload = D_00237940 + D_00221204.n;
            queued = 1;
            D_00237940[D_00221204.n].clut = image->addr;
            upload->tw = image->w;
            upload->th = image->h;
            upload->fE = image->base;
        }
    }
    if (queued) D_00221204.n++;
    buffer_width = image->w - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->base < (D_001DFCF4[0] >> 8)) psm = 0x1B;
    tex0 = image->base | ((unsigned long)buffer_width << 14);
    tex0 |= (unsigned long)psm << 20;
    tex0 |= (unsigned long)image->w << 26;
    tex0 |= (unsigned long)image->h << 30;
    palette_bits = (unsigned long)palette->base << 37;
    palette_bits |= (unsigned long)0x8000 << 19;
    tex0 |= palette_bits;
    return tex0 | 0x8000000000000000UL;
}
