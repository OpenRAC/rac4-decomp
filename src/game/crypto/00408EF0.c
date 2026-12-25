/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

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
extern u8 D_003CD230[];
extern void func_00403308(void *, s32, s32);
extern s32 asn1_decode_value_simple(void *, s32, s32, s32, s32, void *);
extern s32 codec_error_to_status(s32);

/* Asks the key store (`asn1_decode_value_simple` with D_003CD230) for a record and returns two of its words.
 * Returns 0, or 0x20C when the record reports an error, or the store's error.
 * Parameters: arg0 and arg1 two request words, arg2 receives two output words, arg3 the two-word
 * key. */
s32 func_00408EF0(s32 arg0, s32 arg1, s32 *out_pair, s32 *key_pair) {
    Out out;
    Req req;
    s32 ret;

    func_00403308(&req, 0, sizeof(req));
    req.arg0 = arg0;
    req.arg1 = arg1;
    req.out = &out;
    ret = codec_error_to_status(asn1_decode_value_simple(D_003CD230, 0, key_pair[0], key_pair[1], 0, &req));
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
