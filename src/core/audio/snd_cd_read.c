/* C adapted from the rac3 decomp. */
/* rac3 twin: func_0013CD28 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 snd_streaming_ready_short = 0;
s32 snd_cd_read_pending_short = 0;
s32 snd_cd_read_done_short = 0;
extern volatile s32 snd_cd_status_short[];

extern s32 cd_read(void);
extern s32 snd_cd_sync(s32);
extern void flush_cache(s32);
extern s32 snd_queue_command(s32, s32, void *, s32, long);

/* Reads disc sectors: directly with the CD library when streaming is off, otherwise by queuing
   sound command 0x38. Returns 1 when the read is started, 0 if busy. */
int snd_cd_read(int lba, int sectors, void *dest, unsigned char *mode) {
    int payload[4];

    if (snd_streaming_ready_short == 0) {
        return ((s32 (*)(s32, s32, void *, u8 *))cd_read)(lba, sectors, dest, mode);
    }
    if (snd_cd_sync(1) == 1) {
        return 0;
    }
    snd_cd_status_short[0] = 1;
    snd_cd_status_short[4] = 0;
    flush_cache(0);
    payload[0] = lba;
    payload[1] = sectors;
    payload[2] = (int)dest;
    snd_cd_read_pending_short = 1;
    snd_cd_read_done_short = 0;
    snd_queue_command(0x38, 0xC, payload, 0, 0);
    return 1;
}
