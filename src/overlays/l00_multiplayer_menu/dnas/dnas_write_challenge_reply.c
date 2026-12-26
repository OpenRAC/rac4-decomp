/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004D7658 (src/levels/39_multiplayer_menu/L39_004D7508.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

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
