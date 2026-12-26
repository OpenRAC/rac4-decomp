#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 offs[0x53];
} Row_4645B0;

typedef struct {
    u8 pad[0xDAB8];
    s32 hdr;
    s32 base;
    u8 pad2[0x38];
    Row_4645B0 rows[1];
} State_4645B0;

extern State_4645B0 disc_file_table_pal[];
extern s32 level_load_state[];
extern u8 D_001CFB78[];
extern void disc_read_start_pal(s32, s32, s32, s32, void *, s32, s32);

s32 level_chunk_read_file(s32 i) {
    State_4645B0 *s = disc_file_table_pal;
    s32 n = level_load_state[0x1C];
    s32 arg = level_load_state[0x2A];
    s32 start = s->rows[n].offs[i];
    s32 size = s->rows[n].offs[i + 1] - start;

    if (size > 0) {
        disc_read_start_pal(0, arg, start + s->base, size, D_001CFB78, 0, 0);
    }
    return 1;
}
