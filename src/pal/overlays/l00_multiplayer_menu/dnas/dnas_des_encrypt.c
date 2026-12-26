/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef s32 (*PrepareRequest)(u32 source, Request **request);
typedef s32 (*PrepareRequestWithOptions)(u32 source, u32 options, Request **request);
typedef s32 (*PrepareRequestFromFields)(const void *field0, const void *field8,
                                        const void *field10, u32 options, Request **request);
typedef s32 (*TransferRequest)(Request *request, void *buffer, u32 position, u32 count);
typedef s32 (*FinishRequest)(Request *request);

extern s32 dnas_init_des_encrypt(u32 source, Request **request);
extern s32 dnas_init_des_cbc_encrypt_mp_menu(u32 source, u32 options, Request **request);
extern s32 dnas_finish_encrypt(Request *request);

extern s32 dnas_init_des_decrypt_menu(u32 source, Request **request);
extern s32 dnas_init_des_cbc_decrypt_mp_menu(u32 source, u32 options, Request **request);
extern s32 dnas_finish_decrypt_menu(Request *request);

extern s32 dnas_init_des_decrypt_mp(u32 source, Request **request);
extern s32 dnas_finish_decrypt_mp_pal(Request *request);

extern s32 dnas_init_des_cbc_encrypt_mp(u32 source, u32 options, Request **request);
extern s32 dnas_encrypt_update(Request *request, void *buffer, u32 position, u32 count);
extern s32 dnas_finish_encrypt_resident(Request *request);

extern s32 dnas_init_triple_cbc_encrypt(const void *field0, const void *field8,
                             const void *field10, u32 options, Request **request);
extern s32 dnas_finish_triple_encrypt(Request *request);

extern s32 dnas_init_triple_cbc_decrypt(const void *field0, const void *field8,
                             const void *field10, u32 options, Request **request);
extern s32 dnas_finish_triple_decrypt(Request *request);

static inline s32 transfer_and_finish(s32 status, Request **request, void *buffer,
                                      u32 position, u32 count, TransferRequest transfer,
                                      FinishRequest finish)
{
    if (status != 0 || transfer(*request, buffer, position, count) != 0)
        return -1;
    return finish(*request) == 0 ? 0 : -1;
}

static inline s32 run_transfer(void *buffer, u32 source, u32 position, u32 count,
                               PrepareRequest prepare, TransferRequest transfer,
                               FinishRequest finish)
{
    Request *request;
    return transfer_and_finish(prepare(source, &request), &request, buffer,
                               position, count, transfer, finish);
}

static inline s32 run_transfer_with_options(void *buffer, u32 source, u32 position,
                                            u32 options, u32 count,
                                            PrepareRequestWithOptions prepare,
                                            TransferRequest transfer, FinishRequest finish)
{
    Request *request;
    return transfer_and_finish(prepare(source, options, &request), &request, buffer,
                               position, count, transfer, finish);
}

static inline s32 run_transfer_from_fields(void *buffer, const void *field0,
                                            const void *field8, const void *field10,
                                            u32 position, u32 options, u32 count,
                                            PrepareRequestFromFields prepare,
                                            TransferRequest transfer, FinishRequest finish)
{
    Request *request;
    return transfer_and_finish(prepare(field0, field8, field10, options, &request),
                               &request, buffer, position, count, transfer, finish);
}

/* Encrypts count units of the buffer with a three-key CBC request. Returns 0, or -1. */
s32 dnas_triple_cbc_encrypt(void *buffer, const void *field0, const void *field8, const void *field10, u32 position, u32 options, u32 count)
{
    return run_transfer_from_fields(buffer, field0, field8, field10, position, options, count,
                                    dnas_init_triple_cbc_encrypt, dnas_update_triple_encrypt, dnas_finish_triple_encrypt);
}

/* Decrypts count units of the buffer with a three-key CBC request. Returns 0, or -1. */
s32 dnas_triple_cbc_decrypt(void *buffer, const void *field0, const void *field8, const void *field10, u32 position, u32 options, u32 count)
{
    return run_transfer_from_fields(buffer, field0, field8, field10, position, options, count,
                                    dnas_init_triple_cbc_decrypt, dnas_update_triple_decrypt_menu, dnas_finish_triple_decrypt);
}

s32 dnas_triple_cbc_decrypt_three_keys(void *buffer, const void *field0, const void *field8, const void *field10, u32 position, u32 options, u32 count) {
    return run_transfer_from_fields(buffer, field0, field8, field10, position, options, count,
                                    dnas_init_triple_cbc_decrypt, dnas_update_triple_decrypt_menu, dnas_finish_triple_decrypt);
}

/* Encrypts count units of the buffer with a single-key DES request. Returns 0, or -1. */
s32 dnas_des_encrypt(void *buffer, u32 key, u32 position, u32 count)
{
    return run_transfer(buffer, key, position, count, dnas_init_des_encrypt,
                        dnas_encrypt_blocks, dnas_finish_encrypt);
}

/* Decrypts count units of the buffer with a single-key DES request. Returns 0, or -1. */
s32 dnas_des_decrypt_menu(void *buffer, u32 key, u32 position, u32 count)
{
    return run_transfer(buffer, key, position, count, dnas_init_des_decrypt_menu,
                        dnas_decrypt_blocks_menu, dnas_finish_decrypt_menu);
}

/* Decrypts a buffer with a single key: sets up a context, processes c bytes and finishes.
   Returns 0 or -1. */
s32 dnas_des_decrypt_mp(void *buffer, u32 source, u32 position, u32 count)
{
    return run_transfer(buffer, source, position, count, dnas_init_des_decrypt_mp,
                        dnas_decrypt_blocks_mp, dnas_finish_decrypt_mp_pal);
}

/* Encrypts count units of the buffer with a single-key DES CBC request set up with an IV.
   Returns 0, or -1. */
s32 dnas_des_cbc_encrypt_menu(void *buffer, u32 key, u32 position, u32 iv, u32 count)
{
    return run_transfer_with_options(buffer, key, position, iv, count,
                                     dnas_init_des_cbc_encrypt_mp_menu, dnas_encrypt_blocks, dnas_finish_encrypt);
}

/* Decrypts count units of the buffer with a single-key DES CBC request set up with an IV.
   Returns 0, or -1. */
s32 dnas_des_cbc_decrypt(void *buffer, u32 key, u32 position, u32 iv, u32 count)
{
    return run_transfer_with_options(buffer, key, position, iv, count,
                                     dnas_init_des_cbc_decrypt_mp_menu, dnas_decrypt_blocks_menu, dnas_finish_decrypt_menu);
}

/* Encrypts a buffer in CBC mode: sets up a context from the key and options, processes and
   finishes. Returns 0 or -1. */
s32 dnas_des_cbc_encrypt_mp(void *buffer, u32 source, u32 position, u32 options, u32 count)
{
    return run_transfer_with_options(buffer, source, position, options, count,
                                     dnas_init_des_cbc_encrypt_mp, dnas_encrypt_update, dnas_finish_encrypt_resident);
}

s32 dnas_triple_cbc_encrypt_two_key(void *buffer, const void *field0, const void *field8, u32 position, u32 options, u32 count)
{
    return dnas_triple_cbc_encrypt(buffer, field0, field8, field0, position, options, count);
}
