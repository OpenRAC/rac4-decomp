#include "common.h"
#include "names/levels.h"

/* Sets the five SHA-1 state words to their initial values. */
void dnas_sha1_init(u32 *state) {
    state[0]=0x67452301; state[1]=0xEFCDAB89; state[2]=0x98BADCFE; state[3]=0x10325476; state[4]=0xC3D2E1F0;
}
