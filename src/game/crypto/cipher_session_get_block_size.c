#include "common.h"
#include "names/game.h"

/* Stores the session block size (at +0x74) in *block_size and returns 0. */
s32 cipher_session_get_block_size(char *session, s32 *block_size) {
    *block_size = *(s32 *)(session + 0x74);
    return 0;
}
