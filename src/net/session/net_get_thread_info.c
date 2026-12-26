/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 w[12]; } Info;
extern void *libc_memset(void *, s32, u32);
extern s32 refer_thread_status(s32, Info *);
/* Copies the 48-byte record that `refer_thread_status` returns for the id into the caller's buffer and
   sets the written length. Returns 2 for bad arguments. */
s32 net_get_thread_info(s32 id, Info *out, u32 buffer_size, s32 *written) {
    Info info;
    if (written == 0) {
        return 2;
    }
    *written = 0;
    if (out == 0) {
        return 2;
    }
    if (buffer_size < sizeof(Info)) {
        return 2;
    }
    libc_memset(&info, 0, sizeof(Info));
    if (refer_thread_status(id, &info) != -1) {
        *out = info;
        *written = sizeof(Info);
    }
    return 0;
}
