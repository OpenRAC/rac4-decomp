/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 dnas_write_request_word(s32);
s32 dnas_write_record_tag(s32, s32);

/* Writes a tag then the tagged data into out and returns the number of bytes written. */
s32 dnas_write_tagged_request(s32 out, s32 source) {
    s32 cursor = out + dnas_write_request_word(out);

    return cursor + dnas_write_record_tag(cursor, source) - out;
}
