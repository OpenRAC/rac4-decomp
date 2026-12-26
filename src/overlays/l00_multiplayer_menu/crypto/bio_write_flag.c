#include "common.h"
#include "names/levels.h"

typedef struct Bio Bio;
struct Bio {
    char _p0[0x14];
    s32 flags;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the write bit of a BIO. */
s32 bio_write_flag(Bio *bio) {
    return bio->flags & 2;
}
