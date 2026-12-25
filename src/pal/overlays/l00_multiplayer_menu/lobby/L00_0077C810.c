#include "common.h"
#include "names/pal/core.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 func_L00_00782528(s32, s32, s32, s32);
typedef struct {
    s32 f0;
    s32 count;
    u32 entries;
} L_006CD5F0;
typedef struct {
    u8 padding_0[0x198];
    u8 list_enabled;
    u8 list_pending;
    u8 padding_19A[0x16];
    s32 list_capacity;
    L_006CD5F0 f1B4;
    L_006CD5F0 f1C0;
    s32 pool;
    u32 entries;
} Type1;
extern s32 func_L00_00782528(s32, s32, s32, s32);
extern s32 func_L00_007824D0(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the channel list storage once: a record pool and two pointer arrays, one for the
   visible page and one for the page being received. */
void func_L00_0077C810(Type1 *channels, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 pool_bytes;
    u32 align;
    L_006CD5F0 *visible;
    L_006CD5F0 *incoming;
    if (channels->list_enabled == 0) {
        channels->list_pending = 0;
        channels->list_capacity = capacity;
        channels->list_enabled = 1;
        cursor = base;
        pool_bytes = func_L00_00782528(base, capacity * 2, 132, 4);
        channels->pool = func_L00_007824D0(cursor, pool_bytes, 132, 4);
        cursor += pool_bytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        channels->entries = cursor;
        libc_memset((void *)cursor, 0, channels->list_capacity * 8);
        visible = &channels->f1B4;
        incoming = &channels->f1C0;
        visible->f0 = 0;
        visible->entries = channels->entries;
        visible->count = 0;
        incoming->f0 = 0;
        incoming->entries = channels->list_capacity * 4 + channels->entries;
        incoming->count = 0;
    }
}
