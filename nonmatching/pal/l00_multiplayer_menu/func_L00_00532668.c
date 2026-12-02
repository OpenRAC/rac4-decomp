/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 72/76. Scans the 12-byte entries by key. The signed-count variant is one word short and lays out the early exits differently.
 * Reproduce with tools/check_func.py --version pal func_L00_00532668 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00532668
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00532668.c --diff. */
#include "common.h"

typedef struct {
    const void *key;
    u8 pad04[8];
} PalKeyDescriptor;

typedef struct {
    s32 count;
    u32 capacity;
    PalKeyDescriptor *descriptors;
} PalKeyDescriptorTable;

PalKeyDescriptor *func_L00_00532668(PalKeyDescriptorTable *table, const void *key)
{
    PalKeyDescriptor *entry;
    s32 count;

    if (key != NULL) {
        count = table->count;
        entry = table->descriptors;
        while (count-- != 0) {
            if (entry->key == key) {
                return entry;
            }
            ++entry;
        }
    }
    return NULL;
}
