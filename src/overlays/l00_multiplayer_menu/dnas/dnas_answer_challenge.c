/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CD638 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern u8 D_0049E660[];
extern u8 D_0049E680[];
extern s32 dnas_des_encrypt(s32, s32, s32, s32);
extern s32 dnas_triple_cbc_decrypt_three_keys(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_build_challenge_reply(u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 dnas_random_menu(void);

/* Process challenge with input and report. Fill response and tag and
 * return zero or a negative status. */
s32 dnas_answer_challenge(void *input, void *report, void *challenge, void *response, void *tag) {
    u8 decoded[0x120];
    u8 key[32];
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L00_00509438, 0, func_L00_005336A0);
    if (dnas_report_initialized != 1) {
        ret = -8;
        goto wipe;
    }
    if (dnas_des_encrypt((s32)D_0049E660, (s32)D_0049E680, (s32)key, 4) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (dnas_triple_cbc_decrypt_three_keys((s32)challenge, (s32)key, (s32)(key + 16), (s32)(key + 8), (s32)decoded, (s32)(key + 24), 0x24) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (dnas_build_challenge_reply(input, report, decoded, response, tag) < 0) {
        ret = -0x1F5;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *q = decoded;
        for (i = 0; i < 0x120; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_00509438, 0, func_L00_005336A0);
    return ret;
}
