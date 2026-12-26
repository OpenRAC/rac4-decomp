/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session[];

typedef struct {
    u8 b[0x168];
} Block;

// Clears a byte in the record at +0x3C of the global and copies a 0x168-byte block into it.
void mp_clan_find_by_id_reply(Block *src) {
    u8 *base = *(u8 **)(mp_session[0] + 0x3C);

    base[0x23C] = 0;
    *(Block *)(base + 0x240) = *src;
}
