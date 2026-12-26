/* C adapted from OpenRAC/rac3-decomp func_L39_004D1480. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L00_005329F0(s32, s32 *, s32 *, s32, s32, s32);
extern void func_003FD538__pal(s32 *);

s32 dnas_des_cbc_encrypt_finish_mp(s32 a0) {
    s32 buf[4];
    s32 v;
    s32 r;

    do {
        r = func_L00_005329F0(a0, buf, &v, 0, 0, 0);
    } while (0);
    func_003FD538__pal(&a0);
    return r;
}
