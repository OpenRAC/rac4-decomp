/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

s32 web_get_heap();
void func_01EF0550(s32, s32);

/* Frees both strings of a pair. */
void func_01F040B0(Type1 *pair) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = web_get_heap();
    temp_v0_2 = pair->f0;
    temp_a0 = temp_v0;
    if (temp_v0_2 != 0) {
        func_01EF0550(temp_a0, temp_v0_2);
    }
    temp_a1 = pair->f4;
    if (temp_a1 != 0) {
        func_01EF0550(temp_v0, temp_a1);
    }
}
