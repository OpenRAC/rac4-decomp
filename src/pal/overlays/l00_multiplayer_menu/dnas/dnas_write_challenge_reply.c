/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D7658. */
#include "common.h"
#include "names/pal/levels.h"

extern u8 D_L00_004889E4[];
extern s32 func_L00_00509938(void *, void *, void *, void *, void *);

/* Builds the reply to the server's challenge into the destination and returns 0x90, or a
   negative error. */
s32 dnas_write_challenge_reply(void *out)
{
    u8 *challenge_data = D_L00_004889E4;
    s32 result = func_L00_00509938(challenge_data, challenge_data + 0x10000, challenge_data + 0x10130, out, challenge_data + 0x10100);

    if (result >= 0) {
        result = 0x90;
    }
    return result;
}
