/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x14];
    s32 (*f14)();
};
struct Type1 {
    char _p0[0x10];
    Type2 *f10;
    char _p14[0xC];
    s32 f20;
};

s32 crypto_error_to_status(s32);

/* Calls the method at +0x14 of the object's algorithm and returns 0 or the translated error. */
s32 alg_vt14_call_checked(Type1 *object) {
    s32 result;

    result = object->f10->f14(object->f20);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return 0;
}
