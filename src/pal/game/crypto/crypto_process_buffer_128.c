/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { s32 a; s32 b; } Args;

extern MenuTransferKey block_buffer_cipher_algorithm;
extern s32 crypto_get_block_cipher_method(s32 *);
extern s32 crypto_get_pair_key_type(const MenuTransferDescriptor **);
s32 alg_decrypt_update_checked(Request *, s32, s32 *, u32, s32, s32, s32, s32);
s32 alg_decrypt_finish_checked(Request *, s32, s32 *, u32, s32, s32);

/* Runs one 0x80-byte input block through a cipher keyed from key_first and key_second and stores
   the number of bytes written to output in *output_length. The output must hold at least 0x80
   bytes; any failure returns -1. */
s32 crypto_process_buffer_128(s32 input, s32 input_size, s32 key_first, s32 key_second, s32 output, u32 output_size, s32 *output_length) {
    MenuTransferKey iv = block_buffer_cipher_algorithm;
    Request *cipher = 0;
    PalRecordObject *key_object = 0;
    s32 r;
    Args key_parts;
    s32 update_length;
    s32 final_length;

    while ((r = -1, input_size == 0x80) && output_size >= 0x80
           && (key_parts.b = key_second, key_parts.a = key_first, (r = crypto_handle_new(&cipher)) == 0)
           && (r = crypto_handle_generate_and_set((s32)cipher, crypto_get_block_cipher_method, 0)) == 0
           && (r = crypto_obj_new(&key_object)) == 0) {
        r = crypto_obj_init_with_type(key_object, crypto_get_pair_key_type, &key_parts);
        if (r != 0) {
            break;
        }
        r = alg_load_decrypt_key_checked(cipher, key_object, &iv, 0);
        if (r != 0) {
            break;
        }
        r = alg_decrypt_update_checked(cipher, output, &update_length, output_size, input, 0x80, 0, 0);
        if (r != 0) {
            break;
        }
        r = alg_decrypt_finish_checked(cipher, output + update_length, &final_length, output_size - update_length, 0, 0);
        if (r != 0) {
            break;
        }
        *output_length = update_length + final_length;
        break;
    }
    if (r != 0) {
        r = -1;
    }
    crypto_handle_free(&cipher);
    crypto_obj_free(&key_object);
    return r;
}
