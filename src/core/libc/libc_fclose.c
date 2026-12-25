/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct StdioFile StdioFile;
typedef struct StdioReent StdioReent;

struct StdioReent {
    u8 f00[0x38];
    s32 didinit;
};

struct StdioFile {
    u8 f00[0xC];
    s16 flags;
    u8 f0E[0x0E];
    s32 cookie;
    u8 f20[0xC];
    s32 (*close)(s32);
    u8 f30[0x24];
    StdioReent *reent;
};

extern s32 libc_impure_ptr_view[];

extern s32 libc_fflush(void *);
extern void func_0011C6C0(u8 *);

/* Closes a stream: flushes it if it is writable, calls its close callback and marks it free.
   Returns 0, or -1 if either step failed. */
s32 libc_fclose(u8 *stream) {
    StdioFile *file = (StdioFile *)stream;
    StdioReent *reent;
    s32 result;
    s32 (*close_fn)(s32);

    if (file == NULL) {
        return 0;
    }
    if (file->reent == NULL) {
        file->reent = (StdioReent *)libc_impure_ptr_view[0];
    }
    reent = file->reent;
    if (reent->didinit == 0) {
        func_0011C6C0((u8 *)reent);
    }
    if (file->flags == 0) {
        return 0;
    }
    result = 0;
    if ((u16)file->flags & 8) {
        result = libc_fflush(file);
    }
    close_fn = file->close;
    if (close_fn != NULL) {
        if (close_fn(file->cookie) <= -1) {
            result = -1;
        }
    }
    file->flags = 0;
    return result;
}
