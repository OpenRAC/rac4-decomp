#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 offs[0x53];
} LevelChunkRow;

typedef struct {
    u8 pad[0xDAB8];
    s32 hdr;
    s32 base;
    u8 pad2[0x38];
    LevelChunkRow rows[1];
} LevelChunkTable;

extern LevelChunkTable disc_file_table[];
extern s32 level_load_state[];
extern u8 D_001CFAF8[];
extern void disc_read_start(s32, s32, s32, s32, void *, s32, s32);

/* Reads file i of the current row from the disc into its buffer, if it is not empty. */
s32 level_chunk_read_file(s32 i) {
    LevelChunkTable *s = disc_file_table;
    s32 n = level_load_state[0x1C];
    s32 arg = level_load_state[0x2A];
    s32 start = s->rows[n].offs[i];
    s32 size = s->rows[n].offs[i + 1] - start;

    if (size > 0) {
        disc_read_start(0, arg, start + s->base, size, D_001CFAF8, 0, 0);
    }
    return 1;
}
