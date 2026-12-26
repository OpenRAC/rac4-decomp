/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D05D8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern void dnas_prepare_rpc_nonce_menu(u8 *nonce);
extern void dnas_sha1_mp_menu(u8 *, s32, u8 *);
extern s32 dnas_random_menu(void);
extern u8 dnas_rpc_buffer[];
extern u8 dnas_driver_query_key[];
extern u8 dnas_rpc_client[];
extern u8 D_0049E550[];
extern s32 dnas_driver_rpc_call_menu(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 dnas_compare_bytes(u8 *, u8 *, u32);
extern void dnas_rpc_digest_menu(u8 *, u8 *, u8 *);
extern void dnas_decode_rpc_data_menu(u8 *, u8 *, u32);

/* Issue command to the device driver and copy size bytes into destination
 * after validating the response. Return zero or -1. */
s32 dnas_driver_query_menu(u8 *destination, s32 size, s32 command) {
    u8 length = size;
    u8 hash[20];
    u8 nonce[16];
    u8 digest[20];
    s32 status;
    s32 i;
    s32 j;
    u32 k;
    u8 *payload;

    DNAS_BEGIN(func_L00_0050C3D8, 0, func_L00_005336A0);
    dnas_prepare_rpc_nonce_menu(nonce);
    {
        u8 *b = dnas_rpc_buffer;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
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
        u8 *d = dnas_driver_query_key;
        u8 *s = D_0049E550;

        for (k = 0; k < 8; k++) {
            d[k] = s[k];
        }
    }
    for (k = 0; k < 8; k++) {
        *(dnas_driver_query_key + k) ^= nonce[k];
    }
    if (dnas_driver_rpc_call_menu(dnas_rpc_client, command, 0, (s32)dnas_rpc_buffer, 640, dnas_rpc_buffer, 640, 0, 0) < 0) {
        status = -1;
    } else {
        status = -1;
        dnas_rpc_digest_menu(nonce, dnas_rpc_buffer, digest);
        dnas_decode_rpc_data_menu(dnas_rpc_buffer + 16, digest, 0x270);
        dnas_sha1_mp_menu(dnas_rpc_buffer, length + 16, hash);
        payload = dnas_rpc_buffer + 16;
        /* Publish only a reply with a matching digest. */
        if (dnas_compare_bytes(hash, payload + length, 20) == 0) {
            for (j = 0; j < length; j++) {
                destination[j] = payload[j];
            }
            status = 0;
        }
    }
    dnas_driver_rpc_call_menu(dnas_rpc_client, 0x75C19, 0, (s32)dnas_rpc_buffer, 640, dnas_rpc_buffer, 640, 0, 0);
    {
        u8 *b = dnas_rpc_buffer;

        for (i = 0; i < 640; i++) {
            b[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = hash;

        for (i = 0; i < sizeof(hash); i++) {
            b[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = nonce;

        for (i = 0; i < sizeof(nonce); i++) {
            b[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *b = digest;

        for (i = 0; i < sizeof(digest); i++) {
            b[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050C3D8, 0, func_L00_005336A0);
    return status;
}
