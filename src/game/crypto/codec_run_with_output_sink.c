/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(s32);
extern s32 codec_error_to_status(s32);
extern void codec_output_sink_init(void *, s32);
extern s32 asn1_encode_ctx_init(void *, void *);
extern void asn1_encode_ctx_free(void *);
extern s32 asn1_encode_item(void *, s32, s32, s32 *);
/* Sets up an encoder writing to the output `output` and encodes the value `value` with the description `description`.
   Returns 0 or a status code. */
s32 codec_run_with_output_sink(s32 description, s32 a1, s32 value, s32 output) {
    char sink[8];
    char encoder[0x20];
    s32 path;
    s32 result;
    mem_set_checked(sink, 0, 8);
    mem_set_checked(encoder, 0, 0x20);
    codec_output_sink_init(sink, output);
    result = codec_error_to_status(asn1_encode_ctx_init(encoder, sink));
    if (result == 0) {
        path = 0;
        result = codec_error_to_status(asn1_encode_item(encoder, description, value, &path));
        if (path != 0) {
            lib_free(path);
        }
        asn1_encode_ctx_free(encoder);
    }
    return result;
}
