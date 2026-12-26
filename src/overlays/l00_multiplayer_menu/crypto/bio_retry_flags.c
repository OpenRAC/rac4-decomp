#include "common.h"
#include "names/levels.h"

typedef struct Bio Bio;
struct Bio {
    char _p0[0x14];
    s32 flags;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the low four retry and direction bits of a BIO. */
s32 bio_retry_flags(Bio *bio) {
    return bio->flags & 0xF;
}
