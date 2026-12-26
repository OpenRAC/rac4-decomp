#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 snd_bank_load_error = 0;
s32 snd_bank_load_pending = 0;
s32 snd_error_messages_muted = 0;
s32 snd_bank_load_callback = 0;
u32 D_0021D9C0__gp = 0;
extern u32 snd_bank_load_result;
extern s32 snd_bank_load_result_end;
extern s32 snd_bank_load_arguments[];
extern long snd_bank_load_callback_arg;
extern s32 snd_load_rpc_client[];
extern char str_snd_bank_load_by_loc_load[];
extern char str_snd_bank_load_by_loc_cd[];
extern char str_989snd_c_rpc_collision[];

extern void libc_printf(char *);
extern s32 snd_cd_sync(s32);
extern void dcache_sync_range(u32 *, s32 *);
extern s32 sce_sif_check_stat_rpc(s32 *);
extern s32 snd_dispatch_callbacks(void);
extern void flush_cache(s32);
extern void sce_sif_call_rpc();

/* Starts an asynchronous sound RPC (function 3) with arguments a and b, saving the callback and
   its argument for completion. Does nothing while one is pending or `snd_cd_sync`(1) reports
   busy. */
void snd_bank_load_by_loc(s32 a, s32 b, void (*callback)(s32, long), long callback_arg) {
    snd_bank_load_error = 0;
    if (snd_bank_load_pending != 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_snd_bank_load_by_loc_load);
        }
        return;
    }
    if (snd_cd_sync(1) == 1) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_snd_bank_load_by_loc_cd);
        }
        return;
    }
    D_0021D9C0__gp = -1u;
    dcache_sync_range(&snd_bank_load_result, &snd_bank_load_result_end);
    snd_bank_load_callback = (s32)callback;
    snd_bank_load_arguments[0] = a;
    snd_bank_load_arguments[1] = b;
    snd_bank_load_callback_arg = callback_arg;
    while (sce_sif_check_stat_rpc(snd_load_rpc_client) != 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_989snd_c_rpc_collision);
        }
        snd_dispatch_callbacks();
        flush_cache(0);
    }
    snd_bank_load_pending = 1;
    sce_sif_call_rpc(snd_load_rpc_client, 3, 1, snd_bank_load_arguments, 8, &snd_bank_load_result, 4, 0, 0);
}
