/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 media_null_codec_serial[];

/* Creates the context of the pass-through codec: returns a new serial number. */
u32 media_null_codec_create(void) {
    return ++media_null_codec_serial[0];
}
