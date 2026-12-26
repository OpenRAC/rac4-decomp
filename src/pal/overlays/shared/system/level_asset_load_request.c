#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 a;
    s32 b;
} LevelAssetEntry;

typedef struct {
    u8 pad[0xCC10];
    LevelAssetEntry e[0x80];
} LevelAssetTable;

extern LevelAssetTable disc_file_table_pal[];
extern u8 level_asset_load[];

/* For an index below 0x80 whose two table values are positive, and only when no request is
   pending, records the index and raises the request flag. Returns 1 if it did. */
s32 level_asset_load_request(u32 index) {
    LevelAssetTable *table;
    u8 *load;

    if (index >= 0x80) {
        return 0;
    }
    table = disc_file_table_pal;
    if (table->e[index].a <= 0 || table->e[index].b <= 0) {
        return 0;
    }
    load = level_asset_load;
    if (load[0x12] != 0) {
        return 0;
    }
    *(u32 *)(load + 0xC) = index;
    load[0x16] = 1;
    return 1;
}
