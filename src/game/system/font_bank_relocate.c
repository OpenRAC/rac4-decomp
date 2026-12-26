/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 packets;
    u8 pad14[0x1C - 0x14];
    u16 packetOffset;
    u8 pad1E[0x28 - 0x1E];
    u8 packetCount;
    u8 pad29[0x40 - 0x29];
} Entry;

typedef struct {
    s32 texture;
    s32 pad4[3];
    s32 minFilter;
    s32 magFilter;
    s32 pad18[2];
    s32 clampS;
    s32 clampT;
} Request;

typedef struct {
    u8 pad0[4];
    s16 width;
    s16 height;
    s16 levels;
    s16 base;
    s16 mipBase;
    s16 palette;
} Texture;

typedef struct {
    u8 pad0[0x2C];
    s32 address;
} Heap;

extern Heap vram_layout;
extern Entry *D_00221D00;
extern s32 font_bank_font_count;
extern f32 lod_distance_scale;
extern f32 lod_blend_distances[];
extern s32 D_00241B18[];
extern void lod_update_blend_matrix(void);

/* Takes over a loaded font bank: turns its packet offsets into addresses and rewrites every texture request as the GS registers that select it. */
void font_bank_relocate(s32 *header, Texture *textures) {
    s32 i;
    s32 j;
    s32 n;
    Entry *entries;
    f32 scale;

    font_bank_font_count = header[1];
    scale = *(f32 *)&header[2];
    lod_distance_scale = scale;
    D_00241B18[0] = header[3];
    lod_blend_distances[0] = scale * 6.0f;
    lod_blend_distances[1] = scale * 4.0f;
    lod_blend_distances[2] = scale + scale;
    lod_update_blend_matrix();
    entries = (Entry *)((u8 *)header + header[0]);
    D_00221D00 = entries;
    for (n = 0; n < font_bank_font_count; n++) {
        *(s32 *)&D_00221D00[n].packets = (s32)entries + *(s32 *)&D_00221D00[n].packets;
    }
    for (i = 0; i < font_bank_font_count; i++) {
        for (j = 0; j < D_00221D00[i].packetCount; j++) {
            u64 *p = (u64 *)(D_00221D00[i].packets + D_00221D00[i].packetOffset + j * 0x50);
            Request *request = (Request *)p;
            s32 heap = vram_layout.address >> 8;
            s32 index = request->texture;
            Texture *texture = &textures[index];
            s32 minFilter = request->minFilter;
            s32 magFilter = request->magFilter;
            s32 clampS = request->clampS;
            s32 clampT = request->clampT;
            s32 levels = texture->levels;
            s32 width = texture->width;
            s32 palette = texture->palette + heap;
            s32 mipBase = texture->mipBase + heap;
            s32 base = texture->base + heap;
            s32 widthBits, heightBits, bufferWidth, mipWidth;
            mipWidth = width >> 7;
            if (mipWidth <= 0) mipWidth = 1;
            bufferWidth = width >> 6;
            if (bufferWidth <= 0) bufferWidth = 1;
            heightBits = 30 - plzcw_asm((s32)texture->height);
            widthBits = 30 - plzcw_asm(width);
            p[0] = (u64)0 | ((u64)bufferWidth << 14) | ((u64)0x13 << 20) | ((u64)widthBits << 26)
                 | ((u64)heightBits << 30) | ((u64)1 << 34) | ((u64)base << 37) | ((u64)4 << 61);
            p += 2;
            p[0] = 0 | ((u64)(levels - 1) << 2) | ((u64)1 << 5) | ((u64)magFilter << 6) | ((u64)minFilter << 32);
            p += 2;
            p[0] = (u64)clampS | ((u64)clampT << 2) | ((u64)index << 24);
            p += 2;
            p[2] = 0;
            p[0] = 0 | ((u64)mipWidth << 14) | ((u64)mipBase << 20) | ((u64)1 << 34)
                | ((u64)palette << 40) | ((u64)1 << 54);
        }
    }
}
