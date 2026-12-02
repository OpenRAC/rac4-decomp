/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE ours 132 / disc 136. The positive-capacity guard uses a direct branch to the epilogue instead of the retail branch-likely and separate exit.
 * Compare with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00520BE8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00520BE8.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    u8 pad00[8];
    s32 capacity;
    void **entries;
} PalMenuEntryTable;

s32 func_L00_00520BE8(PalMenuEntryTable *table, s32 count)
{
    s32 capacity = table->capacity;
    void **entries;

    if (capacity < count) {
        if (count <= 0) {
            return 0;
        }
        entries = table->entries;
        if (entries == NULL) {
            entries = func_L00_004FB1D8(count * sizeof(*entries));
        } else {
            entries = func_L00_004FB200(entries, count * sizeof(*entries), capacity * sizeof(*entries));
        }
        if (entries == NULL) {
            return 1;
        }
        table->capacity = count;
        table->entries = entries;
    }
    return 0;
}
