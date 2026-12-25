/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

typedef s32 (*PrepareRequestWithOptions)(u32 source, u32 options, Request **request);
typedef s32 (*TransferRequest)(Request *request, void *buffer, u32 position, u32 count);
typedef s32 (*FinishRequest)(Request *request);
extern s32 func_003F6C80__pal(u32 source, u32 options, Request **request);
extern s32 dnas_finish_decrypt(Request *request);

static inline s32 transfer_and_finish(s32 status, Request **request, void *buffer,
                                      u32 position, u32 count, TransferRequest transfer,
                                      FinishRequest finish)
{
    if (status != 0 || transfer(*request, buffer, position, count) != 0)
        return -1;
    return finish(*request) == 0 ? 0 : -1;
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

s32 func_003F73E0__pal(void *buffer, u32 source, u32 position, u32 options, u32 count)
{
    return run_transfer_with_options(buffer, source, position, options, count,
                                     func_003F6C80__pal, func_003F7090__pal, dnas_finish_decrypt);
}
