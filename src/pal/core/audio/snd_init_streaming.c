#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

s32 D_0021DD3C = 0;
s32 D_0021DD78 = 0;
extern s32 snd_send_sync_command(s32, s32, void *);
extern s32 snd_dispatch_callbacks(void);
extern s32 snd_cd_sync(s32);

/* Starts sound streaming (command 0x2A with four words), waiting first for any pending work.
   Returns the result, which is also stored; returns 0 if already started. */
s32 snd_init_streaming(s32 a, s32 b, s32 c, s32 d) {
    s32 buf[4];
    if (D_0021DD3C == 1) return 0;
    if (D_0021DD78 != 0) {
        while (snd_dispatch_callbacks() != 0);
    }
    snd_cd_sync(0);
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    return D_0021DD3C = snd_send_sync_command(0x2A, 0x10, buf);
}

/* Start a two-word request with a completion callback. */
typedef struct {
    s32 f0;
    s32 f4;
} Request;
typedef void (*Callback)(u32, u64);

extern s32 libc_printf(const char *, ...);
extern void dcache_sync_range(void *, void *);
extern s32 sce_sif_check_stat_rpc(void *);
extern void flush_cache(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, s32);

extern char str_snd_bank_load_by_loc_load[], str_snd_bank_load_by_loc_cd[], str_989snd_c_rpc_collision[];
extern u8 snd_load_rpc_client[];
extern Request snd_bank_load_arguments[];
extern u32 snd_bank_load_result, snd_bank_load_result_end;
extern u64 snd_bank_load_callback_arg;
s32 D_0021DD38 = 0;
s32 D_0021DDA8 = 0;
Callback D_0021DD80 = 0;

/* Starts an asynchronous sound RPC (function 3) with arguments a and b, saving the callback and
   its argument for completion. Does nothing while one is pending or `snd_cd_sync`(1) reports
   busy. From rac3-decomp's func_0013CA30. */
void snd_bank_load_by_loc(s32 first, s32 second, Callback callback, u64 context)
{
    D_0021DD38 = 0;
    if (D_0021DD78) {
        if (!D_0021DDA8)
            libc_printf(str_snd_bank_load_by_loc_load);
        return;
    }
    if (snd_cd_sync(1) == 1) {
        if (!D_0021DDA8)
            libc_printf(str_snd_bank_load_by_loc_cd);
        return;
    }

    snd_bank_load_result = 0xFFFFFFFF;
    dcache_sync_range(&snd_bank_load_result, &snd_bank_load_result_end);
    D_0021DD80 = callback;
    snd_bank_load_arguments[0].f0 = first;
    snd_bank_load_arguments[0].f4 = second;
    snd_bank_load_callback_arg = context;
    while (sce_sif_check_stat_rpc(snd_load_rpc_client)) {
        if (!D_0021DDA8)
            libc_printf(str_989snd_c_rpc_collision);
        snd_dispatch_callbacks();
        flush_cache(0);
    }
    D_0021DD78 = 1;
    sce_sif_call_rpc(snd_load_rpc_client, 3, 1, snd_bank_load_arguments, 8, &snd_bank_load_result, 4, 0, 0);
}
