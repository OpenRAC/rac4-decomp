/* cflags: @ee296 -O2 -G0 -mno-split-addresses -falign-loops=1 */
/* PAL SCES_532.85 near draft.
 * BYTES 13/184 (11 words differ).
 * The table and index use opposite saved registers. The explicit two-word array needs an
 * initialized nonnegative count at most 64 and a valid key. A returning diagnostic does not
 * establish those preconditions. Reconcile the table and entry accessor contracts.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01F0443C__pal nonmatching/pal/net/func_01F0443C.c --diff
 */
#include "common.h"
#include "network_diagnostic.h"

typedef struct {
    s32 entries[64][2];
    s32 count;
} NetworkCallbackTable;

extern s32 func_01F0410C(void *);
extern s32 func_01F0414C(s32 *, s32);
extern char D_0019E050[];

/* Return the value for the first entry matching the key. */
s32 func_01F0443C__pal(NetworkCallbackTable *table, s32 key)
{
    s32 i;
    s32 (*entry)[2];

    if (table->count >= 0x41)
        func_01F0C090(D_0019E050, 0x7D);
    if (key == 0)
        func_01F0C090(D_0019E050, 0x7E);

    i = 0;
    if (table->count > 0) {
        entry = table->entries;
        do {
            if (func_01F0414C(*entry, key) != 0)
                return func_01F0410C(entry);
            ++entry;
        } while (++i < table->count);
    }
    return 0;
}
