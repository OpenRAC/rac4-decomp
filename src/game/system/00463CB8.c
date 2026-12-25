#include "common.h"
#include "names/game_data.h"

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
extern u8 D_001C2040[];
extern u8 D_001CFAF8[];

void func_001634A8(s32 repeat);
u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);

static inline void read_sector_range(u8 **dest, s32 start, s32 count) {
    func_001634A8(1);
    func_00163808(0, (u32)*dest, start, count, (u32)D_001CFAF8, 0, 0);
}

/* Starts reading the first sector range of the current row just below the buffer's end pointer
   and moves that pointer down. Returns 1, or 0 when the row has none. */
s32 func_00463CB8(void) {
    SectorTable *table;
    u8 *toc = D_001C2040;
    s32 start, count, bytes;
    level_load_state.first = NULL;
    table = (SectorTable *)(toc + 0x8000);
    count = table->rows[level_load_state.index].first.count;
    start = table->rows[level_load_state.index].first.start;
    if (count > 0) {
        bytes = count << 11;
        start += table->sectorBase;
        level_load_state.first = level_load_state.end - bytes;
        level_load_state.end = level_load_state.first;
        read_sector_range(&level_load_state.first, start, count);
        return 1;
    }
    return 0;
}
