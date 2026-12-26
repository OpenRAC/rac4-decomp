#include "common.h"
#include "names/game.h"

/* Sets the word at offset 0x28 of the object to 1. */
void cipher_chain_mark_iv_loaded(s32 *arg0) {
    arg0[10] = 1;
}
