/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Connection Connection;

typedef struct {
    s32 (*f0)(s32 *, s32, s32);
    s32 (*f4)(void *, s32, s32, s32, Connection *, s32, s32);
    char _p8[0x10];
    s32 (*f18)(void **);
} Operations;

struct Connection {
    char _p0[0xC];
    Operations *fC;
};

typedef struct {
    char _p0[8];
    s32 f8;
    char _pC[4];
    void *f10;
} Object;

extern s32 buffer_record_resize(void **, s32);
extern s32 crypto_error_to_status(s32);

/* Sizes the state buffer at +0x10 from the algorithm, resizes it, runs the optional +0x18 hook
   and then the set-up method. Returns 0 or the translated error. */
s32 alg_object_run_method(Object *object, s32 key, s32 argument, Connection *connection, s32 extra_a, s32 extra_b)
{
    s32 value;
    s32 result;

    result = connection->fC->f0(&value, key, object->f8);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    result = buffer_record_resize(&object->f10, value);
    if (result != 0) {
        return result;
    }
    if (connection->fC->f18 != NULL) {
        result = connection->fC->f18(&object->f10);
        if (result != 0) {
            return crypto_error_to_status(result);
        }
    }
    result = connection->fC->f4(object->f10, key, object->f8, argument, connection, extra_a, extra_b);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return result;
}
