#include "common.h"

typedef struct {
    u8 pad00[0xBC];
    s16 id;
} Object;

/* Tells whether the object is of class 0x23FA. */
s32 func_0051ADF0(u8 *context, Object *object)
{
    if (!object) {
        return 0;
    }
    return object->id == 0x23FA;
}
