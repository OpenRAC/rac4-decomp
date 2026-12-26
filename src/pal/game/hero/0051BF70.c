#include "common.h"

/* Caller contract in src/pal/game/hero/hero_release_item_slot.c. */
typedef struct Obj Obj;
struct Obj {
    u8 pad[0x20];
    u8 state;
    u8 pad21[0x87];
    void (*callback)(Obj *);
    u8 *data;
    u8 padB0[12];
    s16 id;
};

s32 func_0051BF70(u8 *context, Obj *object)
{
    if (!object) return 0;
    return object->id == 0x23FA;
}
