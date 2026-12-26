#include "common.h"
#include "names/levels.h"

typedef struct Bio Bio;
struct Bio {
    char _p0[0x14];
    s32 flags;
};
/* Update the observed field through the documented pointer offsets. */

/* Clears the low four retry and direction bits of a BIO. */
void bio_reset_retry_flags(Bio *bio) {
    bio->flags = (s32) (bio->flags & ~0xF);
}
