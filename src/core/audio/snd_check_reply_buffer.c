#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_check_stat_rpc(void *);
extern void dcache_invalidate_range(void *, s32);
extern s32 libc_printf(const char *, ...);
extern s32 snd_error_messages_muted;
extern u8 snd_rpc_client_short[];
extern u8 str_989snd_c_sif_says_rpc_isn[];

u32 *snd_reply_buffer = 0;
s32 snd_reply_count = 0;

/* Polls the pending sound reply buffer: returns 1 when there is none or both end markers read -1
   (the reply has arrived), 0 while still waiting. */
s32 snd_check_reply_buffer(void) {
    u32 *reply;

    if (snd_reply_buffer == 0) {
        return 1;
    }
    if (sce_sif_check_stat_rpc(snd_rpc_client_short) != 0) {
        return 0;
    }
    dcache_invalidate_range(snd_reply_buffer, (snd_reply_count << 2) + (s32)snd_reply_buffer + 8);
    reply = snd_reply_buffer;
    if (reply[0] == 0xFFFFFFFF && reply[snd_reply_count + 1] == reply[0]) {
        snd_reply_buffer = 0;
        return 1;
    }
    if (snd_error_messages_muted != 0) {
        return 0;
    }
    libc_printf((const char *)str_989snd_c_sif_says_rpc_isn);
    return 0;
}
