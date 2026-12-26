#include "common.h"
#include "names/net.h"

// Assemble a big-endian 32-bit value from the four bytes at offset 4.
s32 rt_socket_address_get_ipv4(u8 *p) {
    s32 v;
    v = p[4];
    v <<= 8;
    v += p[5];
    v <<= 8;
    v += p[6];
    v <<= 8;
    v += p[7];
    return v;
}
