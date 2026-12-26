/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session[];

typedef struct {
    u8 b[0x148];
} Block;

// Clears a byte in the record at +0x3C of the global and copies a 0x148-byte block into it.
void mp_clan_find_by_name_reply(Block *src) {
    u8 *base = *(u8 **)(mp_session[0] + 0x3C);

    base[0xF0] = 0;
    *(Block *)(base + 0xF4) = *src;
}
