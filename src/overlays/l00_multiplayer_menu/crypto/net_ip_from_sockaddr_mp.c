/* Call the helper with the 32-bit field at +4, then store its return word through the first argument. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct SockAddr SockAddr;
struct SockAddr {
    char _p0[0x4];
    s32 ip;
};

s32 byte_swap_u32(s32);

/* Byte-swaps the IP at offset 4 of a socket address into the first argument. */
void net_ip_from_sockaddr_mp(s32 *ip, SockAddr *address) {
    *ip = byte_swap_u32(address->ip);
}
