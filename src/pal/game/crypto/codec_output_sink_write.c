/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050DB28. */
#include "common.h"
#include "names/pal/game.h"

extern char *mem_copy_checked(char *, char *, s32);
typedef struct CodecOutputBuffer { char *buf; s32 len; } CodecOutputBuffer;
typedef struct CodecOutputSink { s32 pad0; CodecOutputBuffer *s; } CodecOutputSink;
extern char *lib_malloc(s32);

/* Stores a copy of c bytes from b in the empty output buffer of a. Returns 0x804 when the buffer
   is already set and 0x803 when allocation fails. */
s32 codec_output_sink_write(CodecOutputSink *holder, char *data, s32 length)
{
    CodecOutputBuffer *output;
    char *copy;
    if (holder->s->buf != 0)
        return 0x804;
    copy = lib_malloc(length);
    holder->s->buf = copy;
    if (copy == 0)
        return 0x803;
    output = holder->s;
    output->len = length;
    mem_copy_checked(output->buf, data, length);
    return 0;
}
