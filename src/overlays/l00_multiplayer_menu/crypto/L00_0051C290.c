/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/level_00.h"
#include "names/levels.h"

extern HashTable *obj_name_table;
extern MenuEntryArray *obj_name_free_funcs;

extern s32 func_L00_0051C080(void);
extern void *func_L00_004F8A38(HashTable *, void *);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);

typedef struct {
    s32 index;
    u32 indirect;
    void *key;
    void *value;
} RegistryEntry;

typedef void (*RegistryRelease)(void *, s32, void *);

/* Adds a registry entry under the given index, releasing the entry it replaces; returns 1 on success. */
s32 func_L00_0051C290(void *key, s32 index, void *value)
{
    RegistryEntry *entry;
    RegistryEntry *old;
    MenuEntryArray *releases;
    u32 indirect;

    if (obj_name_table == NULL && !func_L00_0051C080()) {
        return 0;
    }
    indirect = index & 0x8000;
    index &= ~0x8000;
    entry = crypto_malloc(sizeof(*entry));
    if (entry == NULL) {
        return 0;
    }
    entry->index = index;
    entry->key = key;
    entry->indirect = indirect;
    entry->value = value;
    old = func_L00_004F8A38(obj_name_table, entry);
    if (old != NULL) {
        releases = obj_name_free_funcs;
        if (releases != NULL) {
            s32 count = releases->count;
            s32 slot = old->index;
            if (slot < count) {
                ((RegistryRelease)releases->entries[slot])(old->key, slot, old->value);
            }
        }
        crypto_free(old);
    } else if (obj_name_table->allocationFailures != 0) {
        return 0;
    }
    return 1;
}
