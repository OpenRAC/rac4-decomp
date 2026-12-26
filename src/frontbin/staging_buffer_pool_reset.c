/* cflags: -Wuninitialized */
#include "common.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

typedef struct {
    u32 first;
    u8 gap[44];
    u32 saved;
    u32 clear;
} GlobalView;
extern GlobalView staging_buffer_pool;

typedef struct {
    u32 first;
    u32 second;
    u8 tail[8];
} Record;
extern Record staging_buffer_records[];

/* Clears the first two words of 64 records, copies the first word at `staging_buffer_pool` to its saved
   slot and zeroes the slot after it. Returns -1. */
s32 staging_buffer_pool_reset(void) {
    Record *entry = staging_buffer_records;
    s32 remaining = 63;

    staging_buffer_pool.clear = 0;
    staging_buffer_pool.saved = staging_buffer_pool.first;
    do {
        entry->first = 0;
        remaining--;
        entry->second = 0;
        entry++;
    } while (remaining >= 0);
    return remaining;
}
