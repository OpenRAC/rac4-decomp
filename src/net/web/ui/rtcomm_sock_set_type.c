#include "common.h"
#include "names/net.h"

/* Sets the object's word at offset 0x98. */
void rtcomm_sock_set_type(void *object, s32 value) {
    *(s32 *)((u8 *)object + 152) = value;
}
