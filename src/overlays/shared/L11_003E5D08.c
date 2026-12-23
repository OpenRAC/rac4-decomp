#include "common.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
} Obj;

/* Clears flag 2 of the object. */
void func_L11_003E5D08(Obj *obj) {
    obj->flags &= ~2;
}
