/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    s32 length;
} Record;

typedef struct {
    s32 field;
    void *first;
    void *second;
} Pair;

extern u8 D_003CD228[], D_003CD1B0[], D_003CD220[], D_003CD3D0[];
extern s32 alg_fetch_or_make_entry(void *, u8 **, void *);
extern s32 crypto_pool_alloc(void *, void **, s32);
extern void func_00403308(void *, s32, s32);
extern s32 codec_run_with_output_sink(void *, s32, Pair *, Record *);
extern s32 codec_error_to_status(s32);
extern s32 func_00408FB8(Record *, void *, void *, Record *);
extern s32 func_003FE980__pal(void *, void **, s32);
extern void lib_free(void *);

/* Reserve a record, fill it from a pair of entries, and free temporary storage. */
s32 func_00408C10__pal(void **out, void *owner)
{
    Record tmp;
    Pair pair;
    u8 *source;
    Record *record;
    s32 error = alg_fetch_or_make_entry(owner, &source, D_003CD228);

    if (error)
        return error;
    error = crypto_pool_alloc(owner, out, sizeof(Record));
    if (error == 0)
        goto prepare;
    return error;

finish:
    error = func_00408FB8(record, D_003CD220, D_003CD3D0, &tmp);
    if (!error)
        error = func_003FE980__pal(owner, &record->data, record->length);
    goto cleanup;

prepare:
    record = *out;
    tmp.data = NULL;
    func_00403308(&pair, 0, sizeof(pair));
    pair.first = source;
    pair.second = source + 8;
    error = codec_error_to_status(codec_run_with_output_sink(D_003CD1B0, 0, &pair, &tmp));
    if (!error)
        goto finish;

cleanup:
    lib_free(tmp.data);
    return error;
}
