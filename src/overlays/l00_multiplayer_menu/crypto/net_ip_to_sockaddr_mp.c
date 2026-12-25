/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memset(void *, s32, s32);
extern s32 func_005664A8(s32);

/* Clears a 16-byte socket address and stores the byte-swapped IP from ip at offset 4. */
void net_ip_to_sockaddr_mp(u8 *address, s32 *ip) {
    libc_memset(address, 0, 0x10);
    *(s32 *)(address + 4) = func_005664A8(*ip);
}
