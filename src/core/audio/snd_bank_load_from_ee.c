#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt,...);
extern void flush_cache(s32);
extern void dcache_sync_range(void *, void *);
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_check_stat_rpc(void *p);
extern s32 snd_dispatch_callbacks(void);
extern char str_989snd_c_rpc_collision[];
extern char str_snd_bank_load_from_ee_load[];
extern char str_989snd_c_rpc_call_has_failed[];
extern char snd_load_rpc_client_short[];
extern s32 snd_bank_load_arguments_short[];
extern u32 snd_bank_load_result_short;
extern s32 snd_bank_load_error;
s32 snd_bank_load_pending = 0;
s32 snd_error_messages_muted = 0;

// Waits for the slot at `snd_load_rpc_client_short` to open, stores arg0 and returns the reply value or 0 on failure.
s32 snd_bank_load_from_ee(s32 arg0) {
    snd_bank_load_error = 0;
    if (snd_bank_load_pending != 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_snd_bank_load_from_ee_load);
        }
        return 0;
    }
    snd_bank_load_result_short = 0xFFFFFFFF;
    dcache_sync_range(&snd_bank_load_result_short, &snd_bank_load_result_short + 1);
    snd_bank_load_arguments_short[0] = arg0;
    while (sce_sif_check_stat_rpc(snd_load_rpc_client_short) != 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_989snd_c_rpc_collision);
        }
        snd_dispatch_callbacks();
        flush_cache(0);
    }
    if (sce_sif_call_rpc(snd_load_rpc_client_short, 0x57, 1, snd_bank_load_arguments_short, 4, &snd_bank_load_result_short, 4, 0, 0) < 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_989snd_c_rpc_call_has_failed);
        }
        snd_bank_load_error = 0x106;
        return 0;
    }
    if (snd_bank_load_result_short == 0xFFFFFFFF) {
        do {
            flush_cache(0);
        } while (snd_bank_load_result_short == 0xFFFFFFFF);
    }
    return snd_bank_load_result_short;
}
