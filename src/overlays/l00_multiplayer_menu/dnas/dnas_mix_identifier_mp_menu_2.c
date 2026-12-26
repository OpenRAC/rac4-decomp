/* cflags: -fno-strength-reduce -fno-schedule-insns2 */
#include "common.h"
#include "names/levels.h"
/* XOR eight bytes into the second buffer. */
unsigned char *dnas_mix_identifier_mp_menu_2(unsigned char *a, unsigned char *b)
{
    int i;
    for (i = 0; i < 8; i++)
        b[i] ^= a[i];
    return b;
}
