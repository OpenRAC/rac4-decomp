#include "common.h"

typedef struct ResourceRecord {
    void *buffer;
    u32 handle;
} ResourceRecord;

extern u8 D_001C2040[];
extern ResourceRecord *func_004993D8(void *descriptor, s32 sectorBase);

static inline u32 add_address(u32 base, u32 offset)
{
    return base + offset;
}

/* Acquires the cached asset for a description and returns its handle, or 0. A negative sector
   base uses the one stored in the table at D_001C2040. */
u32 func_00499CA0(void *description, s32 sector_base)
{
    ResourceRecord *record;

    if (sector_base < 0) {
        u8 *archive = (u8 *)add_address((u32)D_001C2040, 0x8000);
        sector_base = *(s32 *)(archive + 0x3444);
    }
    record = func_004993D8(description, sector_base);
    if (record) {
        return record->handle;
    }
    return 0;
}
