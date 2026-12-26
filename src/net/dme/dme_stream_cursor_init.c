/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 start, end, position, fc, status; } StreamCursor;
/* Initializes a context and validates its bounds. */
s32 dme_stream_cursor_init(StreamCursor *cursor, u32 start, u32 end) {
    s32 result = 0;
    if (cursor != NULL) {
        cursor->status = 0;
        cursor->start = start;
        cursor->position = start;
        cursor->end = end;
        cursor->fc = 0;
        if (start == 0) {
            cursor->status = 2;
            return 0;
        }
        if (end == 0 || start >= end) {
            cursor->status = 2;
            return 0;
        }
        result = 1;
    }
    return result;
}
