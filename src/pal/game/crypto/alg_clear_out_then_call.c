/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 rsa_public_final(void *);

/* Clears *output_length, then runs the RSA public final step. */
s32 alg_clear_out_then_call(void *state, s32 arg1, s32 *output_length)
{
    *output_length = 0;
    return rsa_public_final(state);
}
