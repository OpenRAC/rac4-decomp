#include "common.h"
#include "names/levels.h"

/* Returns the word at +0x18 of a stream object, its retry reason. */
s32 bio_retry_reason(void *bio) {
    return *(s32 *)((u8 *)bio + 24);
}
