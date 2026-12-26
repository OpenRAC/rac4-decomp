#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x64C];
    u32 base_sector;
    u8 pad650[0x18];
    u32 level_sector;
    u32 level_sector_count;
} DiscFileTable;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Block;

extern DiscFileTable disc_file_table;
extern u8 *level_read_buffer_ceiling[];
extern s32 level_file_load_state[2];
extern u8 level_file_read_default_ceiling[];
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32, u32, u32, u32, u32, s32, s32);

/* Places the read buffer right below the end of memory (or below `level_read_buffer_ceiling`) and starts reading into it. */
s32 level_file_read_start(void) {
    u32 size = ((disc_file_table.level_sector_count * 2048) + 0x106F) & ~0xFFF;
    s32 to;

    if (level_read_buffer_ceiling[0] != 0) {
        u32 end = (u32)(level_read_buffer_ceiling[0] - 0x80);

        level_file_load_state[1] = (end - size) & ~0xF;
    } else {
        level_file_load_state[1] = ((u32)level_file_read_default_ceiling - size) & ~0xF;
    }
    ((Block *)level_file_load_state[1])->f8 = 0x80;
    to = level_file_load_state[1] + ((Block *)level_file_load_state[1])->f8;
    disc_read_wait(1);
    disc_read_blocking(0, to, disc_file_table.level_sector + disc_file_table.base_sector, disc_file_table.level_sector_count, 0, 0, 0);
    return 1;
}
