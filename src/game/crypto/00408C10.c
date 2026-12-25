/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern u8 D_003CD220[];
extern char D_003CD1B0[];
extern void func_00403308(void *, s32, s32);
extern s32 codec_error_to_status(s32);
typedef struct S { s32 a; u8 *b; u8 *c; } S;
typedef struct S_00408C10_Buf { u8 *p; s32 n; } S_00408C10_Buf;
extern char D_003CD228[];
extern u8 D_003CD3D0[];
extern s32 alg_fetch_or_make_entry(void *, s32 **, char *);
extern void *codec_run_with_output_sink(void *, s32, S *, void **);
extern s32 func_00408FB8(void *, void *, void *, void **);
extern s32 func_003FE980(void *, void *, s32);
extern void lib_free(void *);

/* Builds a key entry from the cached entry D_003CD228: allocates a pool record, runs the key
 * store query for it (`codec_run_with_output_sink`), formats the result through func_00408FB8 and stores its
 * size with func_003FE980. Returns 0 or an error code; the temporary buffer is freed.
 * Parameters: arg0 receives the record, arg1 the context. */
s32 func_00408C10(void **out_rec, void *ctx) {
    void *result[2];
    S d;
    S_00408C10_Buf buf;
    s32 status;
    void *rec;

    status = alg_fetch_or_make_entry(ctx, (s32 **)&buf.p, (char *)D_003CD228);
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
        func_00403308(&d, 0, sizeof(d));
        d.b = buf.p;
        d.c = buf.p + 8;
        status = codec_error_to_status((s32)codec_run_with_output_sink(D_003CD1B0, 0, &d, result));
        if (status != 0) break;
        status = func_00408FB8(rec, D_003CD220, D_003CD3D0, result);
        if (status != 0) break;
        status = func_003FE980(ctx, rec, ((s32 *)rec)[1]);
    } while (0);
    lib_free(result[0]);
    return status;
}
