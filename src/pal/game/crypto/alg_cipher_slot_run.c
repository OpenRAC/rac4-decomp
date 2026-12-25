/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Context Context;
typedef struct { s32 h; s32 cur; void (*cb)(s32); } Buffer;

typedef struct {
    s32 (*f0)(s32 *, s32, s32, Context *, s32, s32);
    s32 (*f4)(s32, s32, s32, s32, Context *, s32, s32);
    char _p8[0xC];
    char _p14[4];
    s32 (*f18)(Buffer *);
} Operations;

struct Context { char _p0[0xC]; Operations *fC; };
typedef struct { char _p0[8]; s32 f8; char _pC[4]; Buffer f10; } Object;
extern s32 buffer_record_resize(Buffer *, s32);
extern s32 crypto_error_to_status(s32);

/* Sizes the state buffer at +0x10 from the algorithm, resizes it, runs the optional +0x18 hook
   and then the set-up method. Returns 0 or the translated error. */
s32 alg_cipher_slot_run(Object *object, s32 key, s32 argument, Context *context, s32 extra_a, s32 extra_b)
{
    s32 size;
    s32 result;

    result = context->fC->f0(&size, key, object->f8, context, extra_a, extra_b);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    result = buffer_record_resize(&object->f10, size);
    if (result != 0) {
        return result;
    }
    if (context->fC->f18 != NULL) {
        result = context->fC->f18(&object->f10);
        if (result != 0) {
            return crypto_error_to_status(result);
        }
    }
    result = context->fC->f4(object->f10.h, key, object->f8, argument, context, extra_a, extra_b);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
