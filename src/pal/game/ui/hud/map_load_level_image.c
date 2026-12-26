#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 b[16];
} Blob16;

typedef struct {
    s32 x0;
    s32 x4;
} Cur;

typedef struct {
    s32 sector_offset;
    s32 sector_count;
} Pair;

typedef struct {
    u8 pad0[0xB444];
    s32 xB444;
    u8 padB448[0xB8C8 - 0xB448];
    Pair tblB8C8[20];
    u8 padB968[0xC330 - 0xB968];
    Pair tblC330[20];
} Big;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern Cur map_state[];
extern Blob16 D_00308C70;
extern Blob16 D_003D91B0[];
extern Big disc_file_table_pal;

extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking_pal(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void *image_unpacker_get_pal(s32);
extern s32 image_unpacker_set_buffers_pal(void *, void *, s32);
extern void *hud_image_buffer_get_upper(void);

/* Picks the map picture for a level number and variant, reads it from disc and hands it to the
   unpacker; does nothing when it is already loaded. */
void map_load_level_image(s32 a0, s32 a1)
{
    s32 r;
    s32 n;
    s32 idx;
    Big *s;
    void *o;

    r = a0 % 20;
    if (r == 5 && a1 == 1) {
        n = 9;
    } else if (r == 1 && is_online_game == 0 && D_0021EE58 == r) {
        n = 12;
    } else {
        s32 f = a1 == 1;
        if (r != 14) {
            f = 0;
        }
        n = 3;
        if (f == 0) {
            n = r;
        }
    }
    if (n == map_state[0].x4) {
        return;
    }
    idx = (n - 1) % 20;
    map_state[0].x4 = n;
    if (n > 0) {
        s = &disc_file_table_pal;
        if ((s->tblB8C8[idx].sector_count << 11) <= 0x20800) {
            if (is_online_game != 1) {
                disc_read_wait(1);
                disc_read_blocking_pal(0, (u32)hud_image_buffer_get_upper(), s->tblB8C8[idx].sector_offset + s->xB444,
                              s->tblB8C8[idx].sector_count, 0, 0, 0);
            } else {
                disc_read_wait(1);
                disc_read_blocking_pal(0, (u32)hud_image_buffer_get_upper(), s->tblC330[idx].sector_offset + s->xB444,
                              s->tblC330[idx].sector_count, 0, 0, 0);
            }
            D_00308C70 = D_003D91B0[idx];
            o = image_unpacker_get_pal(0);
            image_unpacker_set_buffers_pal(o, hud_image_buffer_get_upper(), 0);
            return;
        }
    }
    image_unpacker_set_buffers_pal(image_unpacker_get_pal(0), 0, 0);
    D_00308C70 = D_003D91B0[0];
}
