/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D7658. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 dnas_challenge_data_buffer[];
extern s32 dnas_answer_challenge(void *, void *, void *, void *, void *);

/* Builds the reply to the server's challenge into the destination and returns 0x90, or a
   negative error. */
s32 dnas_write_challenge_reply(void *out)
{
    u8 *challenge_data = dnas_challenge_data_buffer;
    s32 result = dnas_answer_challenge(challenge_data, challenge_data + 0x10000, challenge_data + 0x10130, out, challenge_data + 0x10100);

    if (result >= 0) {
        result = 0x90;
    }
    return result;
}
