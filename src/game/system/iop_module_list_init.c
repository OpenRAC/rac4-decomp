#include "common.h"
#include "names/game.h"

extern void fill_words(void *p, s32 v, s32 n);

/* Resets an IOP module list: zeroes its counts and byte totals, clears its 25 module entries and
   sets each entry's handle to -1. */
void iop_module_list_init(void *list) {
    s32 *handle;
    s32 i;

    *(s32 *)((u8 *)list + 0x0) = 0;
    *(s32 *)((u8 *)list + 0x4) = 0;
    *(s32 *)((u8 *)list + 0x8) = 0;
    *(s32 *)((u8 *)list + 0xC) = 0;
    fill_words((u8 *)list + 0x10, 0, 0x2328);
    handle = (s32 *)((u8 *)list + 0x21D0);
    i = 0x18;
    do {
        *handle = -1;
        i -= 1;
        handle = (s32 *)((u8 *)handle - 0x168);
    } while (i >= 0);
}
