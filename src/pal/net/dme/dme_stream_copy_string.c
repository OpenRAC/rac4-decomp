/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad0[8];
    char *cursor;
    s32 xC;
    s32 error;
} Stream;

extern s32 net_string_length_bounded(const char *, s32);
extern s32 dme_stream_copy_varint(s32, Stream *, s16 *);
extern s32 dme_stream_copy_bytes(s32, Stream *, char *, s32);

/* Transfer a length-prefixed string and roll back the cursor on failure. */
s32 dme_stream_copy_string(s32 mode, Stream *s, char *text)
{
    s16 length;
    char *saved = s->cursor;

    if (s->error)
        return 0;
    if (!text) {
        s->error = 2;
        return 0;
    }
    if (mode == 1) {
        length = net_string_length_bounded(text, 0x7FFF);
        length++;
        if (length >= 0x7FFF) {
            s->error = 9;
            return 0;
        }
    }
    dme_stream_copy_varint(mode, s, &length);
    if (s->error)
        return 0;
    dme_stream_copy_bytes(mode, s, text, length);
    if (s->error || s->cursor[-1] != 0) {
        s->cursor = saved;
        if (s->error)
            return 0;
        if (s->cursor[-1] != 0) {
            s->error = 9;
            return 0;
        }
    }
    return 1;
}
