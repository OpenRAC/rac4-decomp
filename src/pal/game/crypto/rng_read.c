/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct RngObject RngObject;

typedef struct {
    char _p0[0xC];
    s32 (*read)(RngObject *, s32, s32, s32);
} RngMethods;

struct RngObject {
    char _p0[0xC];
    RngMethods *methods;
};

typedef struct {
    char _p0[0x28];
    RngObject *object;
} RngHandle;

extern s32 crypto_ctx_check_ready(RngHandle *, void (*)(RngObject *));
extern void call_first_method(RngObject *);

/* Reads random data from a generator object through its read method after checking that it is
   ready. Returns 0x21B without an object and 0x21A when it is not ready. */
s32 rng_read(RngHandle *rng, s32 buffer, s32 count, s32 arg3)
{
    s32 error;

    if (rng == NULL) {
        return 0x21B;
    }
    error = crypto_ctx_check_ready(rng, call_first_method);
    if (error != 0) {
        return error == 0x202 ? 0x21A : error;
    }
    return rng->object->methods->read(rng->object, buffer, count, arg3);
}
