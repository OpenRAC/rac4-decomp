/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 44 / disc 48.
 *
 * A nonnegative index selects the next pointer-table entry and returns the
 * address after its four-byte record header plus an unsigned halfword offset.
 * The draft assumes the index selects an existing entry and the offset stays
 * within the record's backing allocation. There are no symbol relocations.
 *
 * Retail reads table + 0x1C even when the index is negative. The candidate
 * annuls that load on the negative path and returns NULL without it. It also
 * uses ordinary pointer loads where retail zero-extends the address words.
 * Both observed direct main callers sign-extend a byte index and immediately
 * read through the returned pointer. The negative-path access remains open.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_0046E430 \
 *   nonmatching/pal/game/func_0046E430.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x1C];
    u32 *records;
} RecordTable;

typedef struct {
    u16 offset;
    u16 f02;
    u8 payload[0];
} Record;

u8 *func_0046E430(s32 index, const RecordTable *table)
{
    if (index >= 0) {
        const Record *record = (const Record *)table->records[index + 1];
        return (u8 *)record->payload + record->offset;
    }
    return NULL;
}
