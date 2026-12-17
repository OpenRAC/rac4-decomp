#include "common.h"

typedef int Vec128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[8];
    f32 f08;
    s32 f0C;
    s32 f10;
    void *f14;
    s32 f18;
    s32 pad1C;
    Vec128 f20;
    Vec128 f30;
} Object;

/* Sets one field of the object, chosen by kind, from value. */
void func_004E24E8(Object *object, s32 kind, void *value)
{
    switch (kind) {
    case 3:
        object->f0C = *(s32 *)value;
        break;
    case 0:
        object->f20 = *(Vec128 *)value;
        break;
    case 1:
        object->f30 = *(Vec128 *)value;
        break;
    case 2:
        object->f08 = *(f32 *)value;
        break;
    case 4:
        object->f10 = *(s32 *)value;
        break;
    case 5:
        object->f14 = value;
        break;
    case 6:
        object->f18 = *(s32 *)value;
        break;
    }
}
