/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_stream_copy_bytes(s32, s32, s32, s32, s32, s32, s32, s32);

/* Serializes a 4-byte value through `dme_stream_copy_bytes`; same body as `net_serialize_word`. */
s32 net_serialize_word_2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dme_stream_copy_bytes(arg0, arg1, arg2, 4, arg4, arg5, arg6, arg7);
}
