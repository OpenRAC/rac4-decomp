/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_004F09A0(s32);
s32 func_L00_004F0A88(s32, s32);

/* Writes a tag then the tagged data into out and returns the number of bytes written. */
s32 dnas_write_tagged_request(s32 out, s32 source) {
    s32 cursor = out + func_L00_004F09A0(out);

    return cursor + func_L00_004F0A88(cursor, source) - out;
}
