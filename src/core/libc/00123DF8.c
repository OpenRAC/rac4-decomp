/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct FileStream FileStream;
struct FileStream {
    char _p0[0x54];
    s32 reent;
};

s32 func_00123E28(s32, void *, s32, s32);

/* Calls the formatter func_00123E28 with the stream's reentrancy pointer, the stream, the format
   and the argument list. */
void func_00123DF8(FileStream *file, s32 format, s32 args) {
    func_00123E28(file->reent, file, format, args);
}
