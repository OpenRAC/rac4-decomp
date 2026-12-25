/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
} Output;

extern Buffer D_003CD218;
extern Buffer D_003CD220;
extern char D_003CD1B0[];
extern s32 func_00408EF0__pal(Buffer *, Buffer *, Pair *, s32);
extern s32 bytes_equal_len_prefixed(Buffer *, Buffer *);
extern void func_00403308(void *, s32, s32);
extern s32 asn1_decode_value_simple(char *, s32, s32, s32, s32, Output *);
extern s32 codec_error_to_status(s32);
extern s32 alg_make_key_digest(void *, u64 *);

/* Reads an algorithm name and parameters from source, accepts only the two known names (0x21E
   otherwise), decodes the two parameter values and stores them as a key record. */
s32 alg_load_named_key(void *context, s32 source)
{
    u64 values[2];
    Pair pair;
    Buffer name;
    Buffer value;
    Output output;
    s32 result;

    result = func_00408EF0__pal(&name, &value, &pair, source);
    if (result != 0) {
        return result;
    }
    if (bytes_equal_len_prefixed(&name, &D_003CD220) == 0 && bytes_equal_len_prefixed(&name, &D_003CD218) == 0) {
        return 0x21E;
    }
    func_00403308(&output, 0, 0xC);
    output.f4 = &values[0];
    output.f8 = &values[1];
    result = codec_error_to_status(asn1_decode_value_simple(D_003CD1B0, 0, pair.f0, pair.f4, 0, &output));
    if (result != 0) {
        return result;
    }
    return alg_make_key_digest(context, values);
}
