#include "common.h"
#include "names/net.h"

/* Returns the object's word at offset 0x98. */
s32 rtcomm_sock_get_type(void *object) {
    return *(s32 *)((u8 *)object + 152);
}
