/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0xC];
    s32 fC;
} Holder;

s32 cbc_get_iv_length(Holder *object, s32 *output)
{
    s32 value = object->fC;
    *output = value;
    return value != 0 ? 0 : 11;
}
