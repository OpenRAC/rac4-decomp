#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0xCC10];
    struct {
        s32 f0;
        s32 f4;
    } fCC10[0x80];
} DiscFileTable;

extern void func_L00_00696160(void);
extern s32 D_0023FF5C[];
extern u8 level_asset_load_short[];
extern DiscFileTable disc_file_table_short[];

// Starts an operation when its state record is ready and optionally waits for completion.
s32 level_asset_load_start(s32 arg0, s32 arg1) {
    s32 ready = D_0023FF5C[0];
    if ((u32)arg0 < 0x80
        && disc_file_table_short[0].fCC10[arg0].f0 > 0
        && disc_file_table_short[0].fCC10[arg0].f4 > 0) {
        if (ready == 0) {
            return 0;
        }
        if (level_asset_load_short[0x12] != 0) {
            return 0;
        }
    } else {
        return 0;
    }
    *(s32 *)(level_asset_load_short + 4) = arg0;
    level_asset_load_short[0x12] = 1;
    *(s32 *)(level_asset_load_short + 0x24) = 1;
    *(s32 *)(level_asset_load_short + 8) = 0;
    level_asset_load_short[0x10] = 0;
    level_asset_load_short[0x11] = 0;
    level_asset_load_short[0x13] = 0;
    level_asset_load_short[0x1B] = 0;
    if (arg1 == 0) {
        do {
            func_L00_00696160();
        } while (level_asset_load_short[0x12] != 0);
    }
    return 1;
}
