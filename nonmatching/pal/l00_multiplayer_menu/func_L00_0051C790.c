/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 276 / disc 284. Inserts or replaces an entry and invokes the old entry handler before releasing it. The allocation-result path and handler load schedule differ.
 * Reproduce with tools/check_func.py --version pal func_L00_0051C790.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0051C790
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0051C790.c --diff. */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"

typedef struct {
    s32 index;
    u32 indirect;
    void *key;
    void *value;
} PalRegistryEntry;

typedef void (*PalRegistryRelease)(void *, s32, void *);

extern HashTable *D_004A03AC;
extern MenuEntryArray *D_004A03BC;
extern s32 D_L00_00476F7C;
extern s32 func_L00_0051C080(void);
extern s32 func_L00_0051C3B0(s32, s32);
extern s32 func_L00_004F8BE0(HashTable *, s32);
extern void *func_L00_004F8F38(HashTable *, void *);

s32 func_L00_0051C790(void *key, s32 index, void *value)
{
    PalRegistryEntry *entry;
    PalRegistryEntry *old;
    MenuEntryArray *releases;
    u32 indirect;

    if (D_004A03AC == NULL && !func_L00_0051C080()) {
        return 0;
    }
    indirect = index & 0x8000;
    index &= ~0x8000;
    entry = func_L00_004FB1D8(sizeof(*entry));
    if (entry == NULL) {
        return 0;
    }
    entry->index = index;
    entry->key = key;
    entry->indirect = indirect;
    entry->value = value;
    old = func_L00_004F8F38(D_004A03AC, entry);
    if (old != NULL) {
        releases = D_004A03BC;
        if (releases != NULL && old->index < releases->count) {
            ((PalRegistryRelease)releases->entries[old->index])(old->key, old->index, old->value);
        }
        func_L00_004FB228(old);
        return 1;
    }
    return D_004A03AC->allocationFailures == 0;
}
