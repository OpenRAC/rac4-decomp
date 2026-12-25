/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x1C];
    u8 *p;
} Obj;

/* Writes the byte at offset 0x5C of the decoder synthesis state to out and returns 0. */
s32 voice_get_synth_byte(Obj *decoder, u8 *flag_out) {
    *flag_out = decoder->p[0x5C];
    return 0;
}
