#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 start;
    s32 count;
} SectorRange;

typedef struct {
    SectorRange first;
    u8 pad08[0x20];
    SectorRange second;
    u8 pad30[0x14C - 0x30];
} SectorRow;

/* View from 0x8000 into `disc_file_table`. Both ranges use the sector base at 0xDABC. */
typedef struct {
    u8 pad00[0x5ABC];
    s32 sectorBase;
    u8 pad5AC0[8];
    SectorRow rows[1];
} SectorTable;

typedef struct {
    u8 pad00[0x70];
    s32 index;
    u8 pad74[0x30];
    u8 *end;
    u8 padA8[0x10];
    u8 *first;
    u8 *second;
} SectorState;

extern SectorState level_load_state;
extern u8 disc_file_table[];
extern u8 D_001CFAF8[];

void disc_read_wait(s32 repeat);
u32 disc_read_blocking(s32, u32, u32, u32, u32, s32, s32);

static inline void readSectorRange(u8 **dest, s32 start, s32 count) {
    disc_read_wait(1);
    disc_read_blocking(0, (u32)*dest, start, count, (u32)D_001CFAF8, 0, 0);
}

/* Reads the second sector range of the current row into the space below the end pointer. */
s32 level_chunk_read_second(void) {
    SectorTable *table;
    u8 *toc = disc_file_table;
    s32 start, count, bytes;
    level_load_state.second = NULL;
    table = (SectorTable *)(toc + 0x8000);
    count = table->rows[level_load_state.index].second.count;
    start = table->rows[level_load_state.index].second.start;
    bytes = count << 11;
    if (count > 0) {
        start += table->sectorBase;
        level_load_state.second = level_load_state.end - bytes;
        readSectorRange(&level_load_state.second, start, count);
        return 1;
    }
    return 0;
}
