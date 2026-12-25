/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/levels.h"

typedef struct PalDescriptorItem PalDescriptorItem;
typedef struct MenuCertificateRecord MenuCertificateRecord;
typedef struct MenuCertificateStore {
    s32 type;
    HashTable *records;
    MenuEntryArray *items;
    u8 padC[8];
    MenuEntryArray *entries;
} MenuCertificateStore;

extern s32 func_L00_00541C38(PalDescriptorItem *);
extern void X509_LOOKUP_free(PalDescriptorItem *);
extern void sk_free(MenuEntryArray *);
extern void crypto_free_ex_data(MenuEntryArray *, s32, MenuEntryArray **);
extern void func_L00_004F8C38(s32, s32);
extern void func_L00_0052DD90(MenuCertificateRecord *);
extern void func_L00_004F8EB0(HashTable *);
extern MenuEntryArray *D_004A1AFC;

void func_L00_0052DDD0(MenuCertificateStore *store)
{
    MenuEntryArray *items = store->items;
    s32 i;

    for (i = 0; i < items->count; i++) {
        PalDescriptorItem *item = items->entries[i];
        func_L00_00541C38(item);
        X509_LOOKUP_free(item);
    }
    sk_free(items);
    crypto_free_ex_data(D_004A1AFC, (s32)store, &store->entries);
    func_L00_004F8C38((s32)store->records, (s32)func_L00_0052DD90);
    func_L00_004F8EB0(store->records);
    crypto_free(store);
}
