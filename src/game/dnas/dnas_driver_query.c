/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D05D8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern void dnas_prepare_rpc_nonce(u8 *nonce);
extern void dnas_sha1(u8 *, s32, u8 *);
extern s32 dnas_random(void);
extern u8 dnas_rpc_buffer[];
extern u8 dnas_driver_query_token[];
extern u8 dnas_rpc_client[];
extern u8 dnas_driver_query_secret[];
extern s32 dnas_rpc_call(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 dnas_compare_bytes_game(u8 *, u8 *, u32);
extern void dnas_rpc_digest(u8 *, u8 *, u8 *);
extern void dnas_decode_rpc_data(u8 *, u8 *, u32);

/* Issue command to the device driver and copy size bytes into destination
 * after validating the response. Return zero or -1. */
s32 dnas_driver_query(u8 *destination, s32 size, s32 command) {
    u8 reply_size = size;
    u8 reply_hash[20];
    u8 nonce[16];
    u8 reply_key[20];
    s32 result;
    s32 i;
    s32 j;
    u32 k;
    u8 *q;

    DNAS_BEGIN(func_003F5AE8, 0, func_00404B10);
    dnas_prepare_rpc_nonce(nonce);
    {
        u8 *b = dnas_rpc_buffer;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *d = dnas_rpc_buffer;
        u8 *s = nonce;

        for (j = 0; j < 16; j++) {
            d[j] = s[j];
        }
    }
    {
        u8 *d = dnas_driver_query_token;
        u8 *s = dnas_driver_query_secret;

        for (k = 0; k < 8; k++) {
            d[k] = s[k];
        }
    }
    for (k = 0; k < 8; k++) {
        *(dnas_driver_query_token + k) ^= nonce[k];
    }
    if (dnas_rpc_call(dnas_rpc_client, command, 0, (s32)dnas_rpc_buffer, 640, dnas_rpc_buffer, 640, 0, 0) < 0) {
        result = -1;
    } else {
        result = -1;
        dnas_rpc_digest(nonce, dnas_rpc_buffer, reply_key);
        dnas_decode_rpc_data(dnas_rpc_buffer + 16, reply_key, 0x270);
        dnas_sha1(dnas_rpc_buffer, reply_size + 16, reply_hash);
        q = dnas_rpc_buffer + 16;
        /* Publish only a reply with a matching digest. */
        if (dnas_compare_bytes_game(reply_hash, q + reply_size, 20) == 0) {
            for (j = 0; j < reply_size; j++) {
                destination[j] = q[j];
            }
            result = 0;
        }
    }
    dnas_rpc_call(dnas_rpc_client, 0x75C19, 0, (s32)dnas_rpc_buffer, 640, dnas_rpc_buffer, 640, 0, 0);
    {
        u8 *b = dnas_rpc_buffer;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = reply_hash;

        for (i = 0; i < sizeof(reply_hash); i++) {
            b[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = nonce;

        for (i = 0; i < sizeof(nonce); i++) {
            b[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = reply_key;

        for (i = 0; i < sizeof(reply_key); i++) {
            b[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_003F5AE8, 0, func_00404B10);
    return result;
}
