#include "common.h"
#include "names/net.h"

/* Initializes an MD5 context: zeroes the byte counters and loads the four initial state words. */
void md5_init(void *ctx) {
    u64 w0 = 0x67452301;
    u64 w1 = 0xEFCDAB89;
    u64 w2 = 0x98BADCFE;
    u64 w3 = 0x10325476;
    *(u64 *)((u8 *)ctx + 0x10) = w0;
    *(u64 *)((u8 *)ctx + 0x28) = w3;
    *(u64 *)((u8 *)ctx + 0x18) = w1;
    *(u64 *)((u8 *)ctx + 0x20) = w2;
    *(u64 *)((u8 *)ctx + 0x8) = 0;
    *(u64 *)((u8 *)ctx + 0x0) = 0;
}
