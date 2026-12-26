#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct AssetLoad {
    char _p0[0x4];
    s32 level;
    s32 f8;
    char _pC[0x4];
    u8 ready;
    u8 f11;
    u8 f12;
    char _p13[0x6];
    u8 has_first_part;
    u8 has_second_part;
    u8 f1B;
    char _p1C[0x4];
    s32 buffer;
    s32 state;
} AssetLoad;

typedef struct LevelAssetExtent {
    s32 a;
    s32 b;
} LevelAssetExtent;

typedef struct DiscToc {
    char _p0[0xCBB4];
    s32 base_sector;
    char _p4BB8[0xC];
    s32 f4BC4;
    char _p4BC8[0xD010 - 0xCBC8];
    LevelAssetExtent e[1];
} DiscToc;

extern AssetLoad level_asset_load[];
extern DiscToc disc_file_table[];
extern s32 level_asset_unpack_address[];

extern s32 snd_dispatch_callbacks(void);
extern void disc_read_wait(s32 repeat);
extern s32 disc_read_start(s32, s32, s32, s32, s32, void (*)(), AssetLoad *);
extern s32 disc_read_is_busy(void);
extern s32 file_decompress_from_disc_buffer();
extern void level_asset_read_done(AssetLoad *arg0, s32 arg1);
extern void func_004FED60();

/* Steps the state machine at `level_asset_load` once the disc is idle: reads the level's asset block,
   unpacks up to two compressed parts of it (the first to `level_asset_unpack_address`, the second to the given
   buffer) and then marks itself ready. */
void level_asset_load_update(void) {
    DiscToc *base;
    s32 off;
    s32 b;

    snd_dispatch_callbacks();
    disc_read_wait(0);
    if (disc_read_is_busy() != 0) {
        return;
    }
    switch (level_asset_load[0].state) {
    case 1:
        base = disc_file_table;
        if (base->e[level_asset_load[0].level].a != 0 && (b = base->e[level_asset_load[0].level].b) != 0) {
            off = level_asset_load[0].buffer + base->f4BC4 - (b << 11);
            disc_read_wait(1);
            disc_read_start(0, off, base->e[level_asset_load[0].level].a + base->base_sector, base->e[level_asset_load[0].level].b, 0, level_asset_read_done, level_asset_load);
        } else {
            level_asset_read_done(level_asset_load, 0);
        }
        break;
    case 2:
        disc_read_start(1, level_asset_load[0].level, 0, 0, 0, func_004FED60, level_asset_load);
        level_asset_load[0].state = 4;
        break;
    case 4: {
        DiscToc *base4 = disc_file_table;
        s32 *hdr4 = (s32 *)(level_asset_load[0].buffer + base4->f4BC4 - (base4->e[level_asset_load[0].level].b << 11));
        if (hdr4[0] != 0) {
            file_decompress_from_disc_buffer((u8 *)hdr4 + hdr4[0] - (base4->e[level_asset_load[0].level].a << 11), level_asset_unpack_address[0]);
            level_asset_load[0].has_first_part = 1;
        } else {
            level_asset_load[0].has_first_part = 0;
        }
        level_asset_load[0].state = 5;
        break;
    }
    case 5: {
        DiscToc *base5 = disc_file_table;
        s32 *hdr5 = (s32 *)(level_asset_load[0].buffer + base5->f4BC4 - (base5->e[level_asset_load[0].level].b << 11));
        if (hdr5[2] != 0) {
            file_decompress_from_disc_buffer((u8 *)hdr5 + hdr5[2] - (base5->e[level_asset_load[0].level].a << 11), level_asset_load[0].buffer);
            level_asset_load[0].has_second_part = 1;
        } else {
            level_asset_load[0].has_second_part = 0;
        }
        level_asset_load[0].state = 6;
        break;
    }
    case 6:
        if (level_asset_load[0].f1B != 0) {
            level_asset_load[0].state = 7;
        }
        break;
    case 7:
        if (level_asset_load[0].f8 != 0) {
            level_asset_load[0].ready = 0;
        } else {
            level_asset_load[0].ready = 1;
        }
        level_asset_load[0].f12 = 0;
        level_asset_load[0].state = 0;
        break;
    }
}
