/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
extern void libc_memset(void *, int, int);

/* Initialize the state and clear its 64-byte buffer. */
void MD5_Init(unsigned int *state)
{
    state[0] = 0x67452301;
    state[1] = 0xEFCDAB89;
    state[2] = 0x98BADCFE;
    state[3] = 0x10325476;
    state[4] = 0;
    state[5] = 0;
    state[22] = 0;
    libc_memset(state + 6, 0, 0x40);
}
