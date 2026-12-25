/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
} Buf9840;

typedef struct {
    u8 pad00[0x8B8C];
    u32 f8B8C;
    Buf9840 f8B90;
    Buf9840 f8BA8;
} Ctx9840;

extern char D_0019E470[];
extern void assert_fail(char *, s32);
extern void func_01F093F0(Ctx9840 *, Buf9840 *);

static inline s32 buf_full(Buf9840 *b)
{
    return b->f4 >= b->f0;
}

/* Records `length` more bytes received into buffer `buffer` at address `data_address`, and writes the buffer out
   once it is full and no write is running. */
void func_01F09840(Ctx9840 *download, s32 a1, Buf9840 *buffer, u32 data_address, u32 length)
{
    if (buffer != &download->f8B90 && buffer != &download->f8BA8) {
        assert_fail(D_0019E470, 0x322);
    }
    if (data_address != buffer->f8 + buffer->f4) {
        assert_fail(D_0019E470, 0x323);
    }
    download->f8B8C += length;
    buffer->f4 += length;
    if (buffer->f0 < buffer->f4) {
        assert_fail(D_0019E470, 0x329);
    }
    if (buf_full(buffer) && download->f8B90.fC == 0 && download->f8BA8.fC == 0) {
        func_01F093F0(download, buffer);
    }
}
