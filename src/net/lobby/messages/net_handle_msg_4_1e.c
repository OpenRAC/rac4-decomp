/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 start; s32 end; s32 position; s32 fC; s32 status; } StreamCursor;
extern u8 net_msg_4_1e_saved_text[];
extern void *libc_memset(void *, s32, u32);
extern void dme_stream_cursor_init(StreamCursor *, u8 *, u8 *);
extern s32 dme_stream_copy_bytes(s32, StreamCursor *, void *, s32);
extern s32 dme_stream_copy_string(s32, StreamCursor *, void *);
/* Handler for message 0x1E of class 4: clears the text buffer and reads two strings from the
   message into it (a 21-byte id and the text after it). Returns the bytes read, or -1 on a read
   error. */
s32 net_handle_msg_4_1e(s32 a, s32 b, s32 c, u8 *message) {
    StreamCursor stream;
    libc_memset(net_msg_4_1e_saved_text, 0, 0x95);
    dme_stream_cursor_init(&stream, message, message + 0x200);
    dme_stream_copy_bytes(2, &stream, net_msg_4_1e_saved_text, 0x15);
    dme_stream_copy_string(2, &stream, net_msg_4_1e_saved_text + 0x15);
    if (stream.status != 0) {
        return -1;
    }
    return stream.position - stream.start;
}
