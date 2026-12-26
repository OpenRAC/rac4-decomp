/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/levels.h"

typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;
typedef struct Type3 Type3;

struct PalItemDescriptor {
    u8 pad00[8];
    void (*destroy)(PalDescriptorItem *);
};

struct PalDescriptorItem {
    u8 pad0[8];
    PalItemDescriptor *descriptor;
    u8 padC[4];
    void *f10;
};
struct Type3 {
    u8 pad0[8];
    void *f8;
};

extern s32 *func_L00_00541B60(s32 *);
extern void X509_LOOKUP_free(PalDescriptorItem *);

/* Find an item by descriptor, otherwise create it and append it to the owner. */
PalDescriptorItem *X509_STORE_add_lookup(Type3 *owner, PalItemDescriptor *descriptor) {
    PalDescriptorItem *item;
    MenuEntryArray *list;
    s32 count;
    s32 i;

    list = owner->f8;
    count = list->count;
    for (i = 0; i < count; i++) {
        item = list->entries[i];
        if (descriptor == item->descriptor) {
            return item;
        }
    }
    item = (PalDescriptorItem *)func_L00_00541B60((s32 *)descriptor);
    if (item == 0) {
        return 0;
    }
    item->f10 = owner;
    if (ssl_session_list_add(owner->f8, (s32)item) != 0) {
        return item;
    }
    X509_LOOKUP_free(item);
    return 0;
}

/* Releases a lookup object: calls its type release handler if present, then frees it. Null is
   ignored. */
void X509_LOOKUP_free(PalDescriptorItem *item)
{
    if (item != NULL) {
        if (item->descriptor != NULL && item->descriptor->destroy != NULL) {
            item->descriptor->destroy(item);
        }
        crypto_free(item);
    }
}
