#include "common.h"
#include "names/levels.h"

/* Returns the byte size of an entry pool: 0x10 of header plus 0x24 per entry. */
s32 mp_mail_pool_bytes(s32 a0, s32 capacity) {
    return capacity * 0x24 + 0x10;
}
