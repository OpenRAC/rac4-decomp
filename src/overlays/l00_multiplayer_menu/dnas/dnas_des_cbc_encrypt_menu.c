/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_0050DF18 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/menu_transfer.h"
#include "names/game.h"
#include "names/levels.h"

typedef s32 (*PrepareRequest)(u32 source, Request **request);
typedef s32 (*PrepareRequestWithOptions)(u32 source, u32 options, Request **request);
typedef s32 (*PrepareRequestFromFields)(const void *field0, const void *field8,
                                        const void *field10, u32 options, Request **request);
typedef s32 (*TransferRequest)(Request *request, void *buffer, u32 position, u32 count);
typedef s32 (*FinishRequest)(Request *request);

extern s32 dnas_encrypt_blocks(u32 source, Request **request);
extern s32 func_L00_0050D2E8(u32 source, u32 options, Request **request);
extern s32 func_L00_0050D780(Request *request);

extern s32 dnas_decrypt_blocks_menu(u32 source, Request **request);
extern s32 dnas_init_des_cbc_encrypt_mp_menu(u32 source, u32 options, Request **request);
extern s32 dnas_finish_encrypt(Request *request);

extern s32 dnas_decrypt_blocks_mp(u32 source, Request **request);
extern s32 func_L00_0055ACF8(Request *request);

extern s32 dnas_init_des_cbc_encrypt(u32 source, u32 options, Request **request);
extern s32 dnas_encrypt_update(Request *request, void *buffer, u32 position, u32 count);
extern s32 dnas_finish_encrypt_resident(Request *request);

extern s32 func_L00_0050D568(const void *field0, const void *field8,
                             const void *field10, u32 options, Request **request);
extern s32 func_L00_0050D7C8(Request *request);

extern s32 func_L00_0050DCA0(const void *field0, const void *field8,
                             const void *field10, u32 options, Request **request);
extern s32 func_L00_0050DF00(Request *request);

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








/* Encrypts count units of the buffer with a single-key DES CBC request set up with an IV.
   Returns 0, or -1. */
s32 dnas_des_cbc_encrypt_menu(void *buffer, u32 key, u32 position, u32 iv, u32 count)
{
    return run_transfer_with_options(buffer, key, position, iv, count,
                                     dnas_init_des_cbc_encrypt_mp_menu, dnas_encrypt_blocks, dnas_finish_encrypt);
}
