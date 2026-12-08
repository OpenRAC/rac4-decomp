/* cflags: @ee296 -O2 -G0 -fno-strength-reduce */
/*
 * PAL SCES_532.85 near miss. BYTES 37/144 (19 words differ).
 * Historical compiled precursor: BYTES 37/144 (19 words differ).
 *
 * Saved-register assignment and the second call's delay slot differ. The getter reads the
 * count after the 128-entry table. The caller must provide a source with at most 128 populated
 * entries, enough free capacity in the destination, and live NUL-terminated strings.
 *
 * The archive reuses NetworkStringPair as in the append helper.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EF2588__pal nonmatching/pal/net/func_01EF2588.c --diff
 */
#include "network_string.h"

typedef struct {
    NetworkStringPair entries[128];
    s32 count;
} TextPairList;

extern s32 func_01EF2624(void *);
extern void func_01EF235C(TextPairList *, char *, char *, s32);

/* Append copies of the counted source entries. */
void func_01EF2588__pal(TextPairList *destination, TextPairList *source, s32 allocator)
{
    s32 count = func_01EF2624(source);
    s32 i = 0;
    if (count > 0) {
        do {
            NetworkStringPair *entry = &source->entries[i++];
            func_01EF235C(destination, entry->first, entry->second, allocator);
        } while (i < count);
    }
}
