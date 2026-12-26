/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 flags;
} Bio;

/* Mark bio for another write by setting its write and retry flags. */
void bio_set_retry_write(Bio *bio) {
    bio->flags |= 10;
}
