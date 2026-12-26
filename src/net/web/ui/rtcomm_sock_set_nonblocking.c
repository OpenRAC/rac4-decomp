#include "common.h"
#include "names/net.h"

/* Sets the object's word at offset 0x78. */
void rtcomm_sock_set_nonblocking(void *object, s32 value) {
    *(s32 *)((u8 *)object + 120) = value;
}
