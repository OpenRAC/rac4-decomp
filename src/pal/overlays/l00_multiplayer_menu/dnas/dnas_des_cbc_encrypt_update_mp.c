/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D13F8. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 alg_encrypt_update_checked_mp_menu(void *, void *, void *, void *, void *, void *, void *, void *);

s32 dnas_des_cbc_encrypt_update_mp(s32 a0, s32 a1, s32 a2, s32 n) {
    s32 out;
    s32 bits;
    s32 r;

    do {
        bits = n * 8;
        r = alg_encrypt_update_checked_mp_menu((void *)a0, (void *)a2, &out, (void *)bits, (void *)a1, (void *)bits, 0, 0);
        if (r != 0) {
            break;
        }
        if (out != bits) {
            r = -2;
        }
    } while (0);
    return r;
}
