/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));
extern s64 func_0047ACC0(s128);

/* Passes the quadword at +0x10 of the object, probably its position, to func_0047ACC0 and
   returns the result. */
s64 func_L01_0059F420(void *object)
{
    return func_0047ACC0(*(s128 *)((u8 *)object + 0x10));
}