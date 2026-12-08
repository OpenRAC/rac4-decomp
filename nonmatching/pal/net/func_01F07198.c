/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-strength-reduce -fno-regmove -falign-jumps=1 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 300 / disc 304.
 *
 * p4.c gives SIZE ours 300 / disc 304. Removing strength reduction and changing jump alignment
 * restored indexed traversal and a 0x50 frame. The first load and saved-register order still
 * differ, as do the entry address temporary, branch-likely back edges and the shared
 * diagnostic exit. The array must contain eight initialized entries and the names list must
 * terminate with NULL; occupied names are valid strings whenever nonnull. Retail chooses the
 * last empty slot and rejects a duplicate with both matching name and value. Future work needs
 * the two-level loop schedule and independent confirmation of the filename binding and the
 * existing 01F07094 caller declaration before landing.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01F07198 nonmatching/pal/net/func_01F07198.c --diff
 */
#include "common.h"
#include "network_diagnostic.h"

typedef struct {
    u32 value;
    const char *name;
} Entry;

extern s32 func_0011A8A0(const char *, const char *);
extern char D_0019E390[];

/* Register the given names in the eight-slot registry. */
s32 func_01F07198(Entry *entries, u32 value, const char **names)
{
    s32 ok = 1;

    if (*names != NULL) {
        do {
            const char *name = *names;
            Entry *empty = NULL;
            Entry *duplicate = NULL;
            s32 i = 0;
            do {
                Entry *entry = &entries[i++];
                if (entry->value == 0)
                    empty = entry;
                else if (entry->name != NULL && func_0011A8A0(entry->name, name) == 0) {
                    if (entry->value == value)
                        duplicate = entry;
                }
            } while (i < 8);

            if (duplicate != NULL) {
                func_01F0C090(D_0019E390, 0x6E);
                ok = 0;
            } else if (empty != NULL) {
                empty->name = name;
                empty->value = value;
            } else {
                func_01F0C090(D_0019E390, 0x79);
                ok = 0;
            }
        } while (*++names != NULL && ok != 0);
    }
    return ok;
}
