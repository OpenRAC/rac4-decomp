/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void lh_free(HashTable *);
extern void func_L00_004F8C38(s32, s32);
extern void sk_free(MenuEntryArray *);

extern HashTable *obj_name_table;
extern MenuEntryArray *obj_name_cmp_funcs;
extern MenuEntryArray *obj_name_hash_funcs;
extern MenuEntryArray *obj_name_free_funcs;
extern s32 obj_name_cleanup_type;
extern s32 func_L00_0051C3B0(s32, s32);

typedef struct {
    s32 index;
    u32 indirect;
    void *key;
    void *value;
} PalRegistryEntry;

/* Removes a name record if the cleanup type filter is negative or matches its type. */
void obj_name_cleanup_entry(const PalRegistryEntry *entry)
{
    if (obj_name_cleanup_type < 0 || obj_name_cleanup_type == entry->index) {
        func_L00_0051C3B0((s32)entry->key, entry->index);
    }
}

void obj_name_cleanup(s32 status)
{
    if (obj_name_table != NULL) {
        u64 lowerLoad = obj_name_table->lowerLoad;
        obj_name_cleanup_type = status;
        obj_name_table->lowerLoad = 0;
        func_L00_004F8C38((s32)obj_name_table, (s32)obj_name_cleanup_entry);
        if (status < 0) {
            lh_free(obj_name_table);
            sk_free(obj_name_hash_funcs);
            sk_free(obj_name_cmp_funcs);
            sk_free(obj_name_free_funcs);
            obj_name_table = NULL;
            obj_name_hash_funcs = NULL;
            obj_name_cmp_funcs = NULL;
            obj_name_free_funcs = NULL;
        } else {
            obj_name_table->lowerLoad = lowerLoad;
        }
    }
}

typedef void (*PalRegistryRelease)(void *, s32, void *);

extern s32 obj_name_init(void);
extern void *lh_insert(HashTable *, void *);

/* Insert the entry and release the one it replaced. */
s32 OBJ_NAME_add(void *key, s32 index, void *value)
{
    PalRegistryEntry *entry;
    PalRegistryEntry *old;
    MenuEntryArray *releases;
    u32 indirect;

    if (obj_name_table == NULL && !obj_name_init()) {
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
    old = lh_insert(obj_name_table, entry);
    if (old != NULL) {
        releases = obj_name_free_funcs;
        if (releases != NULL) {
            s32 count = releases->count;
            s32 slot = old->index;
            if (slot < count) {
                ((PalRegistryRelease)releases->entries[slot])(old->key, slot, old->value);
            }
        }
        crypto_free(old);
    } else if (obj_name_table->allocationFailures != 0) {
        return 0;
    }
    return 1;
}
