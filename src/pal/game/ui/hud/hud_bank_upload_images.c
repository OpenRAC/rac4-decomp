/* C adapted from OpenRAC/rac1-decomp Hud_SendResidentBank. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x34];
    s32 ends[16];
    s32 loaded[16];
} HudCounts;

typedef struct {
    s32 address;
    s16 page;
    u8 width;
    u8 height;
} HudImage;

typedef struct {
    u8 pad0[0xC];
    HudCounts *fC;
    u8 pad10[8];
    HudImage *f18;
} Type3;

extern Type3 hud_texture_tables;
extern s32 hud_bank_image_address[];
extern s32 hud_vram_used_end;
extern void hud_bank_set_address(s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);

/* Uploads the images of one bank to GS memory and records the block of each one. Bank 0 is linked first when needed. */
void hud_bank_upload_images(s32 arg0, s32 arg1, s32 arg2) {
    HudCounts *header;
    s32 address;
    s32 offset;
    s32 first;
    s32 end;
    s32 i;
    s32 block;
    s32 width;
    s32 height;
    s32 size;

    if (hud_texture_tables.fC->loaded[arg0] == 0) {
        hud_bank_set_address(0);
        address = hud_bank_image_address[0];
    } else {
        address = hud_bank_image_address[0];
    }
    offset = arg0 * 4;
    header = hud_texture_tables.fC;
    first = arg0 != 0 ? header->ends[arg0 - 1] : 0;
    i = first;
    end = *(s32 *)((u8 *)hud_texture_tables.fC + offset + 0x34);
    for (; i < end; i++) {
        block = address >> 8;
        width = hud_texture_tables.f18[i].width;
        height = hud_texture_tables.f18[i].height;
        size = 1 << (width + height);
        gs_upload_image(hud_texture_tables.f18[i].address, block, 0x1B, width, height, arg2);
        address += size * 4;
        hud_texture_tables.f18[i].page = block;
        hud_vram_used_end = address;
    }
}
