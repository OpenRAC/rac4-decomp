/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct AlgSlot AlgSlot;
typedef struct AlgorithmMethods AlgorithmMethods;
struct AlgorithmMethods {
    char _p0[0x14];
    s32 (*f14)(s32, u32 *);
};
struct AlgSlot {
    char _p0[0x10];
    AlgorithmMethods *algorithm;
    char _p14[0xC];
    s32 state;
};

s32 crypto_error_to_status(s32);

/* Calls the method at +0x14 of the object's algorithm and returns 0 or the translated error. */
s32 alg_vt14_call_checked(AlgSlot *object, u32 *length) {
    s32 result;

    result = object->algorithm->f14(object->state, length);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
