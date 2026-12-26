/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F88C8 (src/levels/39_multiplayer_menu/L39_004F88C8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct CryptoParam {
    s32 a;
    s32 b;
} CryptoParam;

extern s32 alg_load_decrypt_key_checked_mp_menu(void *, void *, void *, void *);
extern s32 alg_decrypt_update_checked_mp_menu(void *, void *, void *, void *, void *, void *, void *, void *);
extern s32 alg_decrypt_finish_checked_mp_menu(void *, void *, void *, void *, void *, void *);
extern s32 crypto_obj_new(void *);
extern void crypto_obj_free(s32 *);
extern s32 crypto_obj_apply_getter(void *, s32 (*)(void *), s32);
extern CryptoParam dnas_buffer_cipher_algorithm_mp;
extern s32 crypto_handle_new(void **);
extern s32 crypto_handle_generate_and_set(void *, s32 (*)(void **), s32);
extern void crypto_handle_free(void **);
extern s32 func_00543E78(void **);
extern s32 func_L00_00544940(void **);

/* Runs a buffer of len bytes through a cipher set up on the spot and returns the byte count in *outlen: new crypto handle, new object keyed with the 8 bytes (a2, a3), one update call and one final call. Only bits == 0x80 and len >= 0x80 are accepted; the 0x80 byte result goes to out.
 * Returns 0, or -1 on any failure. The handle and object are always freed. */
s32 crypto_process_buffer_128_mp_menu(void *out, s32 key_bits, s32 key_lo, s32 key_hi, void *data, u32 data_len, u32 *outlen)
{
    CryptoParam algorithm;
    CryptoParam key;
    u32 update_len;
    u32 final_len;
    void *handle;
    void *key_obj;
    s32 err;

    algorithm = dnas_buffer_cipher_algorithm_mp;
    handle = 0;
    key_obj = 0;
    do {
        err = -1;
        if (key_bits != 0x80) {
            break;
        }
        if (data_len < 0x80) {
            break;
        }
        key.b = key_hi;
        key.a = key_lo;
        err = crypto_handle_new(&handle);
        if (err != 0) {
            break;
        }
        err = crypto_handle_generate_and_set(handle, func_00543E78, 0);
        if (err != 0) {
            break;
        }
        err = crypto_obj_new((void *)&key_obj);
        if (err != 0) {
            break;
        }
        err = crypto_obj_apply_getter(key_obj, (void *)func_L00_00544940, (s32)&key);
        if (err != 0) {
            break;
        }
        err = alg_load_decrypt_key_checked_mp_menu(handle, key_obj, &algorithm, 0);
        if (err != 0) {
            break;
        }
        err = alg_decrypt_update_checked_mp_menu(handle, data, &update_len, (void *)data_len, out, (void *)0x80, 0, 0);
        if (err != 0) {
            break;
        }
        err = alg_decrypt_finish_checked_mp_menu(handle, (u8 *)data + update_len, &final_len, (void *)(data_len - update_len), 0, 0);
        if (err != 0) {
            break;
        }
        *outlen = update_len + final_len;
    } while (0);
    if (err != 0) {
        err = -1;
    }
    crypto_handle_free(&handle);
    crypto_obj_free((void *)&key_obj);
    return err;
}
