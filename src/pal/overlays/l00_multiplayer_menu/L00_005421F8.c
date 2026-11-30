/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;
typedef struct Type3 Type3;
typedef struct Type4 Type4;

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
struct Type4 {
    s32 f0;
    PalDescriptorItem **f4;
};
struct Type3 {
    u8 pad0[8];
    void *f8;
};

extern s32 func_L00_005086E0(Type4 *, PalDescriptorItem *);
extern s32 *func_L00_00541B60(s32 *);
extern void func_L00_005420E0(PalDescriptorItem *);

/* Find an item by descriptor, otherwise create it and append it to the owner. */
PalDescriptorItem *func_L00_005421F8(Type3 *owner, PalItemDescriptor *descriptor) {
    PalDescriptorItem *item;
    Type4 *list;
    s32 count;
    s32 i;

    list = owner->f8;
    count = list->f0;
    for (i = 0; i < count; i++) {
        item = list->f4[i];
        if (descriptor == item->descriptor) {
            return item;
        }
    }
    item = (PalDescriptorItem *)func_L00_00541B60((s32 *)descriptor);
    if (item == 0) {
        return 0;
    }
    item->f10 = owner;
    if (func_L00_005086E0(owner->f8, item) != 0) {
        return item;
    }
    func_L00_005420E0(item);
    return 0;
}

void func_L00_005420E0(PalDescriptorItem *item)
{
    if (item != NULL) {
        if (item->descriptor != NULL && item->descriptor->destroy != NULL) {
            item->descriptor->destroy(item);
        }
        func_L00_004FB228(item);
    }
}
