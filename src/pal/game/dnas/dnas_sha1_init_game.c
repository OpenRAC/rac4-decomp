#include "common.h"
#include "names/pal/game.h"
/* Initialize five state words. */
void dnas_sha1_init_game(unsigned int *p) {
    p[0] = 0x67452301;
    p[1] = 0xEFCDAB89;
    p[2] = 0x98BADCFE;
    p[3] = 0x10325476;
    p[4] = 0xC3D2E1F0;
}
