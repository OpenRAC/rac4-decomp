/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8AC4];
    s32 f8AC4;
    s32 f8AC8;
};

s32 assert_fail(void *, s32);
extern s32 (*D_0016E394)(s32 *, s32);
extern s32 D_0019B160;

/* Passes `value` and the object's secure session handle to a crypto library hook and records the
   result, asserting when the hook returns non-zero. */
void func_01EE5268(Type1 *connection, s32 *value) {
    s32 temp_v0;
    s32 t;

    t = connection->f8AC4;
    *value = connection->f8AC8;
    temp_v0 = D_0016E394(value, t);
    connection->f8AC8 = (s32) *value;
    if (temp_v0 != 0) {
        assert_fail(&D_0019B160, 0x162);
    }
}
