#include "common.h"
#include "profile_00172160.h"

typedef struct {
    u8 pad00[0x274];
    s32 f274;
} Type1;

s32 func_L00_0075FEA8(const Type1 *object)
{
    return object->f274 != 8 ? D_00172160.region20.words.f34 : D_00172160.region20.words.fD8;
}
