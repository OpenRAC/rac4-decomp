/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F88C8. */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 bytes[8];
} PalTransformDescriptor;

typedef struct {
    s32 first;
    s32 second;
} PalTransformKey;

extern const PalTransformDescriptor dnas_rsa_block_cipher_algorithm_mp;
extern s32 rsa_public_get_method(s32 *output);
extern s32 func_L00_00544E40(void **output);
extern s32 crypto_obj_new_pal(PalRecordObject **object);
extern s32 crypto_obj_apply_getter(void *object, s32 (*read)(void **), s32 kind);
extern s32 alg_load_decrypt_key_checked_mp_menu(Request *request, PalRecordObject *object, PalTransformDescriptor *descriptor, s32 flags);
extern s32 alg_decrypt_update_checked_mp_menu(Request *request, void *output, s32 *written, s32 capacity,
                             const void *input, s32 length, Request *argument, s32 mode);
extern s32 alg_decrypt_finish_checked_mp_menu(Request *request, void *output, s32 *written, s32 capacity, Request *argument, s32 mode);

/* Decrypts a block of 0x80 bytes with an RSA key, given by its bits, the pointer to its data and their size, into
   output and stores the byte count in *written. Only 0x80 key bits and 0x80 bytes or more are accepted. Returns 0, or -1
   on any failure. The handle and the key object are always freed. */
s32 dnas_rsa_decrypt_block_mp(const void *input, s32 length, s32 first, s32 second, u8 *output, u32 capacity, u32 *written)
{
    PalTransformDescriptor descriptor = dnas_rsa_block_cipher_algorithm_mp;
    PalTransformKey key;
    s32 initialSize;
    s32 finalSize;
    Request *request = NULL;
    PalRecordObject *object = NULL;
    s32 status;

    do {
        status = -1;
        if (length != 0x80) {
            break;
        }
        if (capacity < 0x80) {
            break;
        }
        key.second = second;
        key.first = first;
        status = crypto_handle_new(&request);
        if (status != 0) {
            break;
        }
        status = crypto_handle_generate_and_set((s32)request, rsa_public_get_method, 0);
        if (status != 0) {
            break;
        }
        status = crypto_obj_new_pal(&object);
        if (status != 0) {
            break;
        }
        status = crypto_obj_apply_getter(object, func_L00_00544E40, (s32)&key);
        if (status != 0) {
            break;
        }
        status = alg_load_decrypt_key_checked_mp_menu(request, object, &descriptor, 0);
        if (status != 0) {
            break;
        }
        status = alg_decrypt_update_checked_mp_menu(request, output, &initialSize, capacity, input, 0x80, NULL, 0);
        if (status != 0) {
            break;
        }
        status = alg_decrypt_finish_checked_mp_menu(request, output + initialSize, &finalSize, capacity - initialSize, NULL, 0);
        if (status != 0) {
            break;
        }
        *written = initialSize + finalSize;
    } while (0);
    if (status != 0) {
        status = -1;
    }
    crypto_handle_free(&request);
    crypto_obj_free(&object);
    return status;
}
