/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x82C];
    int f82C;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} Type1;
extern void mpeg_ipu_wait_idle(Type1 *);

/* Handles a decoding error that the video decoder reports. */
void func_0013EFD8(Type1 *dec) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        mpeg_ipu_wait_idle(dec);
    }
}
