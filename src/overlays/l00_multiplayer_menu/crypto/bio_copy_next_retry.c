/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Bio Bio;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x18];
    s32 retry_reason;
};
struct Bio {
    char _p0[0x18];
    s32 retry_reason;
    char _p1C[0x8];
    Type2 *next;
};

void bio_add_flags(void *, s32);
s32 bio_retry_flags(void *);

/* Copies the retry flags and retry reason of the next stream in the chain onto this one. */
void bio_copy_next_retry(Bio *bio) {
    bio_add_flags(bio, bio_retry_flags(bio->next));
    bio->retry_reason = (s32) bio->next->retry_reason;
}
