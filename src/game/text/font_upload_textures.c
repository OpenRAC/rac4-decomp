/* cflags: */
/* C from the PAL source src/pal/game/text/font_upload_textures.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 x;
    s16 y;
} Size16;

typedef struct {
    u8 count0;
    u8 count1;
    u8 pad02[0x2E];
    u8 f30[0x10];
    u8 image_formats[0x10];
    Size16 image_sizes[0x10];
    s32 palette_offsets[0x10];
    s32 image_offsets[0x10];
} FontData;

s32 font_textures_reload_pending = 0;
s32 font_texture_refresh_frame = 0;
s32 D_0021ECE4 = 0;
s32 D_0021ECE8 = 0;
extern u32 frame_counter;
extern s32 current_level;
extern u8 D_0021EE18;
extern s32 font_current;
extern FontData *font_texture_banks;
extern s32 font_palette_ids[];
extern s32 font_glyph_texture_ids[];

extern int upload_palette(int a1, int a2);
extern s32 texture_upload_queue_image(s32, s32, s32, s32);
extern void font_select(s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void font_upload_textures(void) {
    s32 i;
    s32 j;

    if (font_texture_refresh_frame == frame_counter && D_0021ECE4 != 0 && D_0021ECE8 != 0 && font_textures_reload_pending == 0) {
        return;
    }
    font_texture_refresh_frame = frame_counter;
    font_textures_reload_pending = 0;
    for (i = 0; i < 3; i++) {
        if (current_level >= 0 && D_0021EE18 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < (&font_texture_banks)[i]->count0; j++) {
            FontData *p = (&font_texture_banks)[i];
            font_palette_ids[i * 16 + j] = upload_palette((s32)p + p->palette_offsets[j], p->f30[j]);
        }
        for (j = 0; j < (&font_texture_banks)[i]->count1; j++) {
            FontData *p = (&font_texture_banks)[i];
            font_glyph_texture_ids[i * 16 + j] = texture_upload_queue_image((s32)p + p->image_offsets[j], p->image_sizes[j].x - 1, p->image_sizes[j].y - 1,
                                             p->image_formats[j] == 0x14 ? 2 : 0);
        }
    }
    font_select(font_current);
}
