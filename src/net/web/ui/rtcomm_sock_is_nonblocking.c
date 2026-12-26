#include "common.h"
#include "names/net.h"

/* Returns the object's word at offset 0x78. */
s32 rtcomm_sock_is_nonblocking(void *object) {
    return *(s32 *)((u8 *)object + 120);
}
