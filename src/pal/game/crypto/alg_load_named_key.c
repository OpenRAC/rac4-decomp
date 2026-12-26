/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

typedef struct {
    s32 data;
    s32 length;
} Pair;

typedef struct {
    s32 f0;
    void *first_value;
    void *second_value;
} Output;

extern Buffer alg_named_key_second_algorithm_id;
extern Buffer alg_named_key_algorithm_id;
extern char alg_named_key_asn1_type[];
extern s32 alg_decode_key_record(Buffer *, Buffer *, Pair *, s32);
extern s32 bytes_equal_len_prefixed(Buffer *, Buffer *);
extern void mem_set_checked(void *, s32, s32);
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

    result = alg_decode_key_record(&name, &value, &pair, source);
    if (result != 0) {
        return result;
    }
    if (bytes_equal_len_prefixed(&name, &alg_named_key_algorithm_id) == 0 && bytes_equal_len_prefixed(&name, &alg_named_key_second_algorithm_id) == 0) {
        return 0x21E;
    }
    mem_set_checked(&output, 0, 0xC);
    output.first_value = &values[0];
    output.second_value = &values[1];
    result = codec_error_to_status(asn1_decode_value_simple(alg_named_key_asn1_type, 0, pair.data, pair.length, 0, &output));
    if (result != 0) {
        return result;
    }
    return alg_make_key_digest(context, values);
}
