#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x34];
    s32 ends[16];
    s32 loaded[16];
} HudCounts;
typedef struct {
    u32 address;
    u16 page;
    u8 width;
    u8 height;
} HudImage;
typedef struct {
    u8 pad0[0xC];
    HudCounts *counts;
    void *f10;
    void *f14;
    HudImage *images;
} HudState;

extern HudState hud_texture_tables;
extern s32 hud_bank_image_address[];
extern s32 hud_vram_used_end;
extern void hud_bank_set_address(s32, s32);
extern void gs_upload_image(u32, s32, s32, s32, s32, s32);

/* Sends the images of one HUD bank to video memory one after the other, loading the resident bank first when this one is not in. */
void hud_bank_upload_images(s32 bank, s32 base, s32 immediate) {
    HudCounts *counts;
    s32 address;
    s32 first;
    s32 offset;
    s32 i;
    s32 end;

    if (hud_texture_tables.counts->loaded[bank] == 0) {
        hud_bank_set_address(0, base);
        address = hud_bank_image_address[0];
    } else {
        address = hud_bank_image_address[0];
    }
    counts = hud_texture_tables.counts;
    offset = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    i = first;
    end = *(s32 *)((u8 *)hud_texture_tables.counts + offset + 0x34);
    for (; i < end; i++) {
        s32 page = address >> 8;
        s32 width = hud_texture_tables.images[i].width;
        s32 height = hud_texture_tables.images[i].height;
        s32 size = 1 << (width + height);

        gs_upload_image(hud_texture_tables.images[i].address, page, 0x1B, width, height, immediate);
        address += size * 4;
        hud_texture_tables.images[i].page = page;
        hud_vram_used_end = address;
    }
}
