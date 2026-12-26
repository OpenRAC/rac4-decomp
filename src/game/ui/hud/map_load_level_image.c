#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 hud_image_buffer_get_upper(void);
extern void *image_unpacker_get(s32 arg0);
extern s32 image_unpacker_set_buffers(void *arg0, s32 arg1, s32 arg2);
extern s32 is_online_game;
extern s32 D_0021EDD8;

typedef struct {
    s32 sector_offset;
    s32 sector_count;
} Pair;

typedef struct {
    u8 pad0[0xB444];
    s32 base_sector;
    u8 padB448[0xB8C8 - 0xB448];
    Pair aB8C8[20];
    u8 padB968[0xC330 - 0xB968];
    Pair aC330[15];
} Type1;

typedef struct {
    u64 f0;
    u64 f8;
} __attribute__((packed)) Type2;

extern Type2 D_003D9138[];
extern Type1 disc_file_table_short[];
extern s32 map_state_short[];
extern Type2 D_308B70[];

/* Picks the map picture for a level number and variant, reads it from disc and hands it to the
   unpacker; does nothing when it is already loaded. */
void map_load_level_image(s32 level, s32 variant) {
    Type1 *b;
    void *unpacker;
    s32 image;
    s32 m;
    s32 t;
    s32 entry;

    m = level % 20;
    if (m == 5 && variant == 1) {
        image = 9;
    } else if (m == 1 && is_online_game == 0 && D_0021EDD8 == m) {
        image = 0xC;
    } else {
        t = variant == 1;
        if (m != 14) {
            t = 0;
        }
        image = 3;
        if (t == 0) {
            image = m;
        }
    }
    if (image != map_state_short[1]) {
        map_state_short[1] = image;
        entry = (image - 1) % 20;
        if (image > 0) {
            b = disc_file_table_short;
            if ((b->aB8C8[entry].sector_count << 11) <= 0x20800) {
                if (is_online_game != 1) {
                    disc_read_wait(1);
                    disc_read_blocking(0, hud_image_buffer_get_upper(), b->aB8C8[entry].sector_offset + b->base_sector, b->aB8C8[entry].sector_count, 0, 0, 0);
                } else {
                    disc_read_wait(1);
                    disc_read_blocking(0, hud_image_buffer_get_upper(), b->aC330[entry].sector_offset + b->base_sector, b->aC330[entry].sector_count, 0, 0, 0);
                }
                D_308B70[0] = D_003D9138[entry];
                unpacker = image_unpacker_get(0);
                image_unpacker_set_buffers(unpacker, hud_image_buffer_get_upper(), 0);
                return;
            }
        }
        unpacker = image_unpacker_get(0);
        image_unpacker_set_buffers(unpacker, 0, 0);
        D_308B70[0] = D_003D9138[0];
    }
}
