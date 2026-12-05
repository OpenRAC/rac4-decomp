/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss. SIZE ours 72 / disc 76. Aligning the instruction streams leaves six words to reconcile,
 * versus fifteen in the earlier draft. A NOP and the loop decrement/advance scheduling differ.
 * No relocations. Reproduce with python3 tools/check_func.py --version pal func_L00_00532668
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00532668.c --diff.
 */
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

/* Scan the table's nonnegative entry count for the supplied key. */
PalKeyDescriptor *func_L00_00532668(PalKeyDescriptorTable *table, const void *key)
{
    PalKeyDescriptor *entry;
    s32 count;

    if (key == NULL)
        return NULL;
    count = table->count;
    entry = table->descriptors;
    for (; count-- != 0; ++entry) {
        if (entry->key == key)
            return entry;
    }
    return NULL;
}
