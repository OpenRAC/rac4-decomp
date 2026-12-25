/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
/* Stores a value at 0x8AB8 of the connection. */
void func_01EEC484(void *connection, s32 value)
{
    *(s32 *)((u8 *)connection + 35512) = value;
}
