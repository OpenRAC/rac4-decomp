/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C[5]; } Info;
extern s32 refer_thread_status(s32, Info *);
/* Queries ids 0 to 255 with `refer_thread_status` and counts the answers whose first word is zero but
   whose word at +0x18 or +0xC is not. */
s32 func_01EC2DE8(s32 *out) {
    Info info;
    s32 count = 0;
    s32 i;
    if (out == 0) {
        return 2;
    }
    *out = 0;
    for (i = 0; i < 256; i++) {
        if (refer_thread_status(i, &info) != -1 && info.f0 == 0) {
            if (info.f18 != 0 || info.fC != 0) {
                count++;
            }
        }
    }
    *out = count;
    return 0;
}
