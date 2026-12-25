#include "common.h"
#include "names/net.h"

/* Sets the four initial state words of an MD5 context and clears its bit count. */
void rt_md5_init(s32 *context) {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;

    w0 = 0x67452301;
    w1 = 0xEFCDAB89;
    w2 = 0x98BADCFE;
    w3 = 0x10325476;
    context[0] = w0;
    context[3] = w3;
    context[1] = w1;
    context[2] = w2;
    context[4] = 0;
    context[5] = 0;
}
