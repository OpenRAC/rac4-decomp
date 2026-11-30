/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"

extern void func_L00_004F8EB0(HashTable *);
extern void func_L00_004F8C38(s32, s32);
extern void func_L00_00508838(MenuEntryArray *);

extern HashTable *D_004A03AC;
extern MenuEntryArray *D_004A03B4;
extern MenuEntryArray *D_004A03B8;
extern MenuEntryArray *D_004A03BC;
extern s32 D_L00_00476F7C;
extern s32 func_L00_0051C3B0(s32, s32);

typedef struct {
    s32 index;
    u32 indirect;
    void *key;
    void *value;
} PalRegistryEntry;

void func_L00_0051C968(const PalRegistryEntry *entry)
{
    if (D_L00_00476F7C < 0 || D_L00_00476F7C == entry->index) {
        func_L00_0051C3B0((s32)entry->key, entry->index);
    }
}

void func_L00_0051C998(s32 status)
{
    if (D_004A03AC != NULL) {
        u64 lowerLoad = D_004A03AC->lowerLoad;
        D_L00_00476F7C = status;
        D_004A03AC->lowerLoad = 0;
        func_L00_004F8C38((s32)D_004A03AC, (s32)func_L00_0051C968);
        if (status < 0) {
            func_L00_004F8EB0(D_004A03AC);
            func_L00_00508838(D_004A03B8);
            func_L00_00508838(D_004A03B4);
            func_L00_00508838(D_004A03BC);
            D_004A03AC = NULL;
            D_004A03B8 = NULL;
            D_004A03B4 = NULL;
            D_004A03BC = NULL;
        } else {
            D_004A03AC->lowerLoad = lowerLoad;
        }
    }
}
