#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x14];
    s32 f14;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the low four retry and direction bits of a BIO. */
s32 bio_retry_flags(Type1 *bio) {
    return bio->f14 & 0xF;
}
