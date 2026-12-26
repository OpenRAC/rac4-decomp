/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 a;
    s32 b;
    s32 err;
} Out;
typedef struct {
    s32 pad;
    s32 arg0;
    s32 arg1;
    Out *out;
} Req;
extern u8 alg_key_record_asn1_type[];
extern void mem_set_checked(void *, s32, s32);
extern s32 asn1_decode_value_simple(void *, s32, s32, s32, s32, void *);
extern s32 codec_error_to_status(s32);

/* Asks the key store (`asn1_decode_value_simple` with `alg_key_record_asn1_type`) for a record and returns two of its words.
 * Returns 0, or 0x20C when the record reports an error, or the store's error.
 * Parameters: arg0 and arg1 two request words, arg2 receives two output words, arg3 the two-word
 * key. */
s32 alg_decode_key_record(s32 arg0, s32 arg1, s32 *out_pair, s32 *key_pair) {
    Out out;
    Req req;
    s32 ret;

    mem_set_checked(&req, 0, sizeof(req));
    req.arg0 = arg0;
    req.arg1 = arg1;
    req.out = &out;
    ret = codec_error_to_status(asn1_decode_value_simple(alg_key_record_asn1_type, 0, key_pair[0], key_pair[1], 0, &req));
    if (ret != 0) {
        return ret;
    }
    if (out.err != 0) {
        return 0x20C;
    }
    out_pair[0] = out.a;
    out_pair[1] = out.b;
    return 0;
}
