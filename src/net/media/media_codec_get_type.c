#include "common.h"
#include "names/net.h"

/* Returns a codec's type. */
s32 media_codec_get_type(void *codec) {
    return *(s32 *)((u8 *)codec + 0);
}
