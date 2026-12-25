#include "common.h"
#include "names/levels.h"

/* Marks a BIO for another read by setting its read and retry bits (0x9). */
void bio_mark_read_retry(u8 *bio) {
    *(u32 *)(bio + 0x14) |= 9;
}
