/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 280 / disc 276.
 *
 * The array grows by ten 12-byte entries. The old allocation is copied and
 * freed, and the emitted body rereads the count and buffer base between the
 * three field writes. Saved-register setup and pointer arithmetic still differ.
 * Counts and size calculations use the target's 32-bit arithmetic and assume
 * an allocation large enough for the resulting byte count.
 *
 * All three call targets are identified in main, frontbin, and level 00, even
 * though each call is four bytes later in the candidate. The positional PAL
 * audit reports 9 mismatches and 0 unresolved references. The byte-copy routine
 * behind each wrapper consumes destination, source, and size. The existing
 * resident and level 00 C wrapper owners both declare eight arguments. The
 * draft's three-argument declaration records the observed call contract and
 * requires a shared prototype repair before integration.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_003FE9E8 \
 *   nonmatching/pal/game/func_003FE9E8.c --diff
 */
#include "menu_record_memory.h"

typedef struct {
    s32 first;
    s32 second;
    s32 third;
} Entry;

typedef struct {
    u32 count;
    u32 capacity;
    Entry *entries;
} Table;

extern s32 func_004033B0(s32 size);
extern void func_00403330(s32 destination, s32 source, s32 size);

static inline u32 entry_bytes(u32 count) { return ((count << 1) + count) << 2; }

s32 func_003FE9E8(Table *table, s32 first, s32 second, s32 third)
{
    u32 count = table->count;
    u32 capacity = count + 10;
    u32 needed = count + 1;
    u32 bytes = entry_bytes(capacity);
    if (table->capacity < needed) {
        Entry *entries = (Entry *)func_004033B0(bytes);
        if (entries == NULL)
            return 0x206;
        func_00403330((s32)entries, (s32)table->entries, entry_bytes(table->count));
        func_00403440(table->entries);
        table->entries = entries;
        table->capacity = capacity;
        count = table->count;
    }
    ((Entry *)((u8 *)table->entries + entry_bytes(count)))->first = first;
    count = table->count;
    ((Entry *)((u8 *)table->entries + entry_bytes(count)))->second = second;
    count = table->count;
    ((Entry *)((u8 *)table->entries + entry_bytes(count)))->third = third;
    table->count = count + 1;
    return 0;
}
