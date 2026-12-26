#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D6E78 (src/levels/39_multiplayer_menu/L39_006D4ED8.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void libc_memset(s32 *, s32, s32);
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} PriorityQueue;
typedef struct {
    s8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s8 fC;
    s8 fD;
    u8 padE[2];
    s32 capacity;
    PriorityQueue f14;
    s32 pool;
    s32 entry_buffer;
} CityList;
/* Initializes the city list in place: a block pool of 100-byte entries and one queue of the
   given capacity. Returns the object. */
s32 mp_cities_initialize(s32 cities, s32 arg1, s32 capacity) {
    CityList *list = (CityList *)cities;
    u32 r;
    u32 m;
    u32 rem;
    u32 a;
    u32 b;
    s32 n;
    PriorityQueue *queue;
    list->f0 = 0;
    list->f4 = -1;
    list->f8 = -1;
    list->fC = 0;
    list->fD = 0;
    list->capacity = capacity;
    b = cities + 0x28;
    m = 4;
    rem = b % m;
    if (rem != 0) {
        b += m - rem;
    }
    r = b;
    n = block_pool_bytes_needed(r, capacity, 100, 4);
    list->pool = block_pool_create(r, n, 100, 4);
    r += n;
    rem = r % m;
    a = r;
    if (rem != 0) {
        a = r + (m - rem);
    }
    r = a;
    list->entry_buffer = r;
    libc_memset((s32 *)r, 0, list->capacity * 4);
    queue = &list->f14;
    queue->compare = 0;
    queue->entries = list->entry_buffer;
    queue->count = 0;
    return cities;
}
s32 mp_cities_initialize(s32, s32, s32);
