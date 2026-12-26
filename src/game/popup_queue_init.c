#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void *libc_memset(void *, s32, s32);
/* Initialize the object and fill its payload with the default byte. */
void popup_queue_init(char *p)
{
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5c) = 0;
    *(s32 *)(p + 0x60) = 0;
    libc_memset(p + 8, 0xcd, 0x50);
    *(s32 *)(p + 0x68) = 1;
    p[0x6c] = 0;
}
