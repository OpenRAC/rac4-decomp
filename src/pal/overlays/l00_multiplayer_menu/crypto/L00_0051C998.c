/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void func_L00_004F8EB0(HashTable *);
extern void func_L00_004F8C38(s32, s32);
extern void sk_free(MenuEntryArray *);

extern HashTable *obj_name_table;
extern MenuEntryArray *D_004A03B4;
extern MenuEntryArray *D_004A03B8;
extern MenuEntryArray *obj_name_free_funcs;
extern s32 D_L00_00476F7C;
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
    if (D_L00_00476F7C < 0 || D_L00_00476F7C == entry->index) {
        func_L00_0051C3B0((s32)entry->key, entry->index);
    }
}

void func_L00_0051C998(s32 status)
{
    if (obj_name_table != NULL) {
        u64 lowerLoad = obj_name_table->lowerLoad;
        D_L00_00476F7C = status;
        obj_name_table->lowerLoad = 0;
        func_L00_004F8C38((s32)obj_name_table, (s32)obj_name_cleanup_entry);
        if (status < 0) {
            func_L00_004F8EB0(obj_name_table);
            sk_free(D_004A03B8);
            sk_free(D_004A03B4);
            sk_free(obj_name_free_funcs);
            obj_name_table = NULL;
            D_004A03B8 = NULL;
            D_004A03B4 = NULL;
            obj_name_free_funcs = NULL;
        } else {
            obj_name_table->lowerLoad = lowerLoad;
        }
    }
}

typedef void (*PalRegistryRelease)(void *, s32, void *);

extern s32 func_L00_0051C080(void);
extern void *func_L00_004F8F38(HashTable *, void *);

/* Insert the entry and release the one it replaced. */
s32 func_L00_0051C790(void *key, s32 index, void *value)
{
    PalRegistryEntry *entry;
    PalRegistryEntry *old;
    MenuEntryArray *releases;
    u32 indirect;

    if (obj_name_table == NULL && !func_L00_0051C080()) {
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
    old = func_L00_004F8F38(obj_name_table, entry);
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
