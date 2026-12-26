/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} KeyWords;
typedef struct {
    s32 f0;
    s32 first_value;
    s32 second_value;
    KeyWords *key;
} KeyRecord;
extern void mem_set_checked(void *, s32, s32);
extern void *codec_run_with_output_sink(void *, s32, KeyRecord *, s32);
extern s32 codec_error_to_status(void *);
extern s32 alg_key_record_asn1_type[];

/* Encodes a record built from the two words of key and the two given values with the `alg_key_record_asn1_type`
   description, writing to target. */
s32 alg_encode_key_record(s32 target, s32 value_a, s32 value_b, KeyWords *key) {
    KeyWords key_words;
    KeyRecord record;

    mem_set_checked(&record, 0, sizeof(record));
    record.first_value = value_a;
    record.second_value = value_b;
    key_words.f0 = key->f0;
    key_words.f4 = key->f4;
    key_words.f8 = 0;
    record.key = &key_words;
    return codec_error_to_status(codec_run_with_output_sink(alg_key_record_asn1_type, 0, &record, target));
}
