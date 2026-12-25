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

/* View from 0x8000 into D_001C2040. Both ranges use the sector base at 0xDABC. */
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

static inline void readSectorRange(u8 **dest, s32 start, s32 count) {
    func_001634A8(1);
    func_00163808(0, (u32)*dest, start, count, (u32)D_001CFAF8, 0, 0);
}

/* Reads the second sector range of the current row into the space below the end pointer. */
s32 func_00463AC0(void) {
    SectorTable *table;
    u8 *toc = D_001C2040;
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
