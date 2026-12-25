#include "common.h"
#include "names/core.h"

typedef struct SFile {
    char pad0[0xE];
    s16 h;
    char pad10[0x44];
    s32 fd;
} SFile;

extern s32 func_0011BF88(s32 a, s32 b);
extern s32 libc_fflush(void *);
extern void libc_fwalk(void *r, s32 (*fn)(void *));

/* Flushes every stream belonging to the given reentrancy structure. */
void libc_cleanup_r(void *reent) {
    libc_fwalk(reent, libc_fflush);
}

/* Stream close callback: closes the stream's descriptor and returns the result. */
s32 libc_sclose(SFile *stream) {
    return func_0011BF88(stream->fd, stream->h);
}
