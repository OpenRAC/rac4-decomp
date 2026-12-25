#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_check_stat_rpc(void *);
extern void func_00127568(void *, s32);
extern s32 libc_printf(const char *, ...);
extern s32 D_0021DD20;
extern u8 D_1BD480[];
extern u8 D_001A4768[];

u32 *snd_reply_buffer = 0;
s32 snd_reply_count = 0;

/* Polls the pending sound reply buffer: returns 1 when there is none or both end markers read -1
   (the reply has arrived), 0 while still waiting. */
s32 func_00158198(void) {
    u32 *reply;

    if (snd_reply_buffer == 0) {
        return 1;
    }
    if (sce_sif_check_stat_rpc(D_1BD480) != 0) {
        return 0;
    }
    func_00127568(snd_reply_buffer, (snd_reply_count << 2) + (s32)snd_reply_buffer + 8);
    reply = snd_reply_buffer;
    if (reply[0] == 0xFFFFFFFF && reply[snd_reply_count + 1] == reply[0]) {
        snd_reply_buffer = 0;
        return 1;
    }
    if (D_0021DD20 != 0) {
        return 0;
    }
    libc_printf((const char *)D_001A4768);
    return 0;
}
