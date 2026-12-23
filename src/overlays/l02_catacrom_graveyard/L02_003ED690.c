#include "common.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
} Obj;

/* Clears flag 2 of the object. */
void func_L02_003ED690(Obj *obj) {
    obj->flags &= ~2;
}
