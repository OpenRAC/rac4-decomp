/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct PalRegistryItem PalRegistryItem;
typedef struct PalRegistryObject PalRegistryObject;

typedef struct {
    s32 (*initialize)(PalRegistryItem *, PalRegistryObject *, s32);
    void *(*allocate)(PalRegistryItem *, PalRegistryObject *);
} PalRegistryMethods;

struct PalRegistryItem {
    PalRegistryMethods *methods;
};

struct PalRegistryObject {
    u8 pad00[0xC];
    s32 count;
    u8 pad10[0x18];
    void *data;
    u32 flags;
};

extern PalRegistryItem D_004A3490;
extern PalRegistryItem D_004A34E0;
extern PalRegistryItem D_004A3530;

s32 crypto_ctx_set_method(PalRegistryObject *object, PalRegistryItem *item, s32 params)
{
    s32 result;

    if (object->count != 0) {
        u32 flags = object->flags;

        if (!((flags & 2) && item == &D_004A3490) &&
            !((flags & 4) && item == &D_004A34E0) &&
            !((flags & 8) && item == &D_004A3530)) {
            return 0x200;
        }
    }

    result = item->methods->initialize(item, object, params);
    if (result != 0) {
        return result;
    }
    if (item->methods->allocate != NULL) {
        void *data = item->methods->allocate(item, object);
        object->data = data;
        if (data == NULL) {
            return 0x206;
        }
    }
    return 0;
}
