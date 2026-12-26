#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u64 tex0;
    u64 second;
} TextureCacheEntry;

typedef struct {
    u32 f0;
    u16 vram_block;
    u16 f6;
} Type2;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x1C];
    s32 f44;
} HudHeader;

typedef struct {
    u8 pad0[0xC];
    HudHeader *header;
    u8 pad10[8];
    Type2 *f18;
    Type2 *f1C;
} HudTextureTables;

extern u8 *display_list_cursor;
extern u8 *texture_upload_section_tag;
extern s32 vram_alloc_base, vram_alloc_ptr, D_00221208;
extern s32 texture_upload_count;
u64 screen_copy_tex0 = 0, D_0021EB68 = 0;
s32 D_0021EB70 = 0;
extern TextureCacheEntry texture_cache_entries[];
extern HudTextureTables hud_texture_tables;
extern s32 vram_layout[];
extern void font_request_texture_refresh(void);

/* Starts a frame of texture uploads: reserves a tag slot in the display list, returns the video
   memory pointer to its base and clears the upload bookkeeping. With mode 0 it also resets the
   per-texture entries. */
void texture_uploads_frame_begin(s32 mode)
{
    s32 i;
    s32 count;
    u8 *cursor = display_list_cursor;
    s32 vram_base = vram_alloc_base;

    texture_upload_section_tag = cursor;
    cursor += 16;
    count = D_00221208;
    display_list_cursor = cursor;
    vram_alloc_ptr = vram_base;
    texture_upload_count = 0;

    if (count > 0) {
        TextureCacheEntry *p = texture_cache_entries;
        s32 n = count;
        do {
            p++->tex0 = 0;
        } while (--n != 0);
    }

    screen_copy_tex0 = 0;
    D_0021EB68 = 0;
    D_0021EB70 = 0;
    if (mode == 0) {
        for (i = 0; i < hud_texture_tables.header->f44; i++) {
            if (hud_texture_tables.f18[i].vram_block >= vram_layout[1] >> 8)
                hud_texture_tables.f18[i].vram_block = 0;
        }
        {
            s32 j;
            for (j = 0; j < hud_texture_tables.header->f24; j++)
                hud_texture_tables.f1C[j].vram_block = 0;
        }
    }
    font_request_texture_refresh();
}
