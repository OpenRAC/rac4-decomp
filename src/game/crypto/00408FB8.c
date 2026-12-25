/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} A;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    A *fC;
} B;
extern void func_00403308(void *, s32, s32);
extern void *codec_run_with_output_sink(void *, s32, B *, s32);
extern void codec_error_to_status(void *);
extern s32 D_003CD230[];

/* Encodes a record built from the two words of key and the two given values with the D_003CD230
   description, writing to target. */
void func_00408FB8(s32 target, s32 value_a, s32 value_b, A *key) {
    A key_words;
    B record;

    func_00403308(&record, 0, sizeof(record));
    record.f4 = value_a;
    record.f8 = value_b;
    key_words.f0 = key->f0;
    key_words.f4 = key->f4;
    key_words.f8 = 0;
    record.fC = &key_words;
    codec_error_to_status(codec_run_with_output_sink(D_003CD230, 0, &record, target));
}
