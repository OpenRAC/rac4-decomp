/* cflags: @ee296 -Os -G0 */
#include "common.h"

typedef struct Type1 {
    char b[35];
} __attribute__((packed)) Type1;

// Copies each 35-byte entry from arg0 into a zero-terminated local, for every entry counted by arg1 / 35.
void func_01F06FB4(Type1 *arg0, u32 arg1) {
    struct { Type1 e; char z; } buf;
    u32 n;

    buf.z = 0;
    for (n = 0; n <= arg1 / sizeof(Type1); n++) {
        buf.e = arg0[n];
    }
}
