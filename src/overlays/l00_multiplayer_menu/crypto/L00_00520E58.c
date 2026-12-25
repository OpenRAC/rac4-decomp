#include "common.h"

// Call the handler at +0x8 with request 0x10 and arg1 by address, or return 0 when there is none.

typedef struct Type1 Type1;

struct Type1 {
    s32 f0;
    s32 f4;
    s32 (*f8)(Type1 *arg0, s32 arg1, s32 *arg2);
};

/* Sends control request 0x10 with the value to the generator's callback. Returns 0 if there is
   none. */
s32 func_L00_00520E58(Type1 *generator, s32 value) {
    s32 request_value = value;

    if (generator == 0 || generator->f8 == 0) {
        return 0;
    }
    return generator->f8(generator, 0x10, &request_value);
}
