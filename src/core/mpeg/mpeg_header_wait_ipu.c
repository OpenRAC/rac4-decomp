/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x82C];
    int last_command;
    u8 pad830[0x868 - 0x830];
    int mpeg;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} MpegDecoder;
extern void mpeg_ipu_wait_idle(MpegDecoder *);

/* Handles a decoding error that the video decoder reports. */
void mpeg_header_wait_ipu(MpegDecoder *dec) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        mpeg_ipu_wait_idle(dec);
    }
}
