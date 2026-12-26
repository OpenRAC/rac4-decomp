/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D1DC8. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_init_triple_cbc_decrypt_mp(s32, s32, s32, s32, s32 *);
extern s32 dnas_update_triple_decrypt_mp(s32, s32, s32, s32);
extern s32 dnas_finish_decrypt_forward_mp(s32);

s32 dnas_triple_cbc_decrypt_mp(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    s32 t;

    if (dnas_init_triple_cbc_decrypt_mp(a1, a2, a3, a5, &t) != 0 || dnas_update_triple_decrypt_mp(t, a0, a4, a6) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_forward_mp(t) ? -1 : 0;
}
