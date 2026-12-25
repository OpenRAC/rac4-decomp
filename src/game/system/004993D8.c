#include "common.h"
typedef struct Block Block;
typedef struct Object Object;
typedef struct Spec {
    s32 id;
    u32 sectors;
} Spec;
typedef struct Entry {
    Block *block;
    Object *object;
    s32 references, unknown;
    Spec *spec;
} Entry;
extern Entry D_002F3950[];
extern Block *func_00499320(u32, s32);
extern s32 func_004A2D90(Object *, void *, s32);
extern void func_00499538(Entry *);
/* Returns the cache entry for an asset description, adding a reference. A new one takes a free
   entry and a buffer big enough for its sectors and is queued for loading; returns 0 when none
   is free. */
Entry *func_004993D8(Spec *spec, s32 sector_base)
{
    Entry *free_entry = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (D_002F3950[i].spec == spec) {
            D_002F3950[i].references++;
            return &D_002F3950[i];
        }
        if (!D_002F3950[i].references && !free_entry)
            free_entry = &D_002F3950[i];
    }
    if (free_entry) {
        Block *b = func_00499320(spec->sectors << 11, 1);
        if (b) {
            free_entry->references++;
            free_entry->unknown = sector_base;
            free_entry->spec = spec;
            func_004A2D90(free_entry->object, 0, 0);
            free_entry->block = b;
            func_00499538(free_entry);
        } else
            free_entry = 0;
    }
    return free_entry;
}
