#include "common.h"
#include "names/levels.h"

/* Sets the given bits in the flags word at +0x14 of a BIO. */
void bio_add_flags(u8 *bio, u32 flags) {
    *(u32 *)(bio + 0x14) |= flags;
}
