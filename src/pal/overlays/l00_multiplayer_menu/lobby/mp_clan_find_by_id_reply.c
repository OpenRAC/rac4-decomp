/* cflags: -mno-split-addresses */
#include "common.h"

#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 b[360];
} Block;

// Clears a byte in the record at +0x3C of the global and copies a 0x168-byte block into it.
void mp_clan_find_by_id_reply(Block *src) {
    u8 *base = *(u8 **)((u8 *)mp_session_pal + 0x3C);

    base[572] = 0;
    *(Block *)(base + 576) = *src;
}
