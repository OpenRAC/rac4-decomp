/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

typedef struct StdioFile StdioFile;
typedef struct StdioGlue StdioGlue;

struct StdioFile {
    u8 pad[0xC];
    s16 flags;
    u8 pad2[0x4A];
};

struct StdioGlue {
    StdioGlue *next;
    s32 count;
    StdioFile *streams;
};

/* Calls the function on every open stream of the reentrancy structure and returns the OR of the
   results. */
s32 libc_fwalk(s32 reent, s32 (*callback)(void *)) {
    StdioGlue *glue = (StdioGlue *)((u8 *)reent + 0x1D8);
    s32 result = 0;
    s32 i;
    StdioFile *stream;

    while (glue != NULL) {
        i = glue->count;
        stream = glue->streams;
        while (--i >= 0) {
            if (stream->flags != 0) {
                result |= callback(stream);
            }
            stream++;
        }
        glue = glue->next;
    }
    return result;
}
