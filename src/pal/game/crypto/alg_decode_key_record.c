/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    Pair pair;
    s32 status;
} Record;

typedef struct {
    s32 f0;
    Buffer *name;
    Buffer *value;
    Record *record;
} Output;

extern char alg_key_record_asn1_type[];
extern void mem_set_checked(void *, s32, s32);
extern s32 asn1_decode_value_simple(s32, s32, s32, s32, s32 *, s32);
extern s32 codec_error_to_status(s32);

s32 alg_decode_key_record(Buffer *name, Buffer *value, Pair *pair, s32 arg3)
{
    Record record;
    Output output;
    Pair *input = (Pair *)arg3;
    s32 result;

    mem_set_checked(&output, 0, sizeof(output));
    output.name = name;
    output.value = value;
    output.record = &record;
    result = codec_error_to_status(asn1_decode_value_simple((s32)alg_key_record_asn1_type, 0, input->f0, input->f4, NULL, (s32)&output));
    if (result != 0) {
        return result;
    }
    if (record.status != 0) {
        return 0x20C;
    }
    pair->f0 = record.pair.f0;
    pair->f4 = record.pair.f4;
    return 0;
}
