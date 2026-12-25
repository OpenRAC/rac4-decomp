/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 flags;
} Bio;

/* Mark bio for another write by setting its write and retry flags. */
void func_L00_004F7210(Bio *bio) {
    bio->flags |= 10;
}
