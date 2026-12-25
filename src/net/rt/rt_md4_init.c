#include "common.h"
#include "names/net.h"

/* Sets the four initial state words of an MD4 context and clears its bit count. */
void rt_md4_init(void *context) {
    u32 *words = (u32 *)context;
    u32 w0 = 0x67452301;
    u32 w1 = 0xEFCDAB89;
    u32 w2 = 0x98BADCFE;
    u32 w3 = 0x10325476;

    words[0] = w0;
    words[3] = w3;
    words[1] = w1;
    words[2] = w2;
    words[4] = 0;
    words[5] = 0;
}
