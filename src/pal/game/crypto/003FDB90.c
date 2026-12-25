/* cflags: -fno-schedule-insns */
#include "common.h"

typedef struct {
    char _p0[0xC];
    s32 fC;
} Holder;

s32 func_003FDB90__pal(Holder *object, s32 *output)
{
    s32 value = object->fC;
    *output = value;
    return value != 0 ? 0 : 11;
}
