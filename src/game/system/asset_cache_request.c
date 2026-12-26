#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct ResourceRecord {
    void *buffer;
    u32 handle;
} ResourceRecord;

extern u8 disc_file_table[];
extern ResourceRecord *asset_cache_acquire(void *descriptor, s32 sectorBase);

static inline u32 add_address(u32 base, u32 offset)
{
    return base + offset;
}

/* Acquires the cached asset for a description and returns its handle, or 0. A negative sector
   base uses the one stored in the table at `disc_file_table`. */
u32 asset_cache_request(void *description, s32 sector_base)
{
    ResourceRecord *record;

    if (sector_base < 0) {
        u8 *archive = (u8 *)add_address((u32)disc_file_table, 0x8000);
        sector_base = *(s32 *)(archive + 0x3444);
    }
    record = asset_cache_acquire(description, sector_base);
    if (record) {
        return record->handle;
    }
    return 0;
}
