/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern u8 alg_named_key_algorithm_id[];
extern char alg_named_key_asn1_type[];
extern void mem_set_checked(void *, s32, s32);
extern s32 codec_error_to_status(s32);
typedef struct KeyStoreQuery { s32 a; u8 *b; u8 *c; } KeyStoreQuery;
typedef struct S_00408C10_Buf { u8 *p; s32 n; } S_00408C10_Buf;
extern char alg_key_digest_type[];
extern u8 D_003CD3D0[];
extern s32 alg_fetch_or_make_entry(void *, s32 **, char *);
extern void *codec_run_with_output_sink(void *, s32, KeyStoreQuery *, void **);
extern s32 alg_encode_key_record(void *, void *, void *, void **);
extern s32 pool_track_or_free(void *, void *, s32);
extern void lib_free(void *);

/* Builds a key entry from the cached entry `alg_key_digest_type`: allocates a pool record, runs the key
 * store query for it (`codec_run_with_output_sink`), formats the result through `alg_encode_key_record` and stores its
 * size with `pool_track_or_free`. Returns 0 or an error code; the temporary buffer is freed.
 * Parameters: arg0 receives the record, arg1 the context. */
s32 alg_store_named_key(void **out_rec, void *ctx) {
    void *result[2];
    KeyStoreQuery d;
    S_00408C10_Buf buf;
    s32 status;
    void *rec;

    status = alg_fetch_or_make_entry(ctx, (s32 **)&buf.p, (char *)alg_key_digest_type);
    if (status != 0) {
        return status;
    }
    status = crypto_pool_alloc(ctx, out_rec, 8);
    if (status != 0) {
        return status;
    }
    do {
        rec = *out_rec;
        result[0] = 0;
        mem_set_checked(&d, 0, sizeof(d));
        d.b = buf.p;
        d.c = buf.p + 8;
        status = codec_error_to_status((s32)codec_run_with_output_sink(alg_named_key_asn1_type, 0, &d, result));
        if (status != 0) break;
        status = alg_encode_key_record(rec, alg_named_key_algorithm_id, D_003CD3D0, result);
        if (status != 0) break;
        status = pool_track_or_free(ctx, rec, ((s32 *)rec)[1]);
    } while (0);
    lib_free(result[0]);
    return status;
}
