/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct BerNode BerNode;
struct BerNode {
    u64 f0;
    s32 f8;
    s16 f10;
    char _pE[0x6];
    u8 f14;
    char _p15[1];
    u8 extra_flags;
};

extern void libc_memset(void *, s32, s32);
extern void *crypto_malloc(unsigned int);
extern void ber_node_set(BerNode *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u8 ber_integer_zero[];

/* Sets a node to an INTEGER with the given value in sign and magnitude bytes, allocating a
   buffer when none is given. Returns 0 or 2. */
s32 ber_node_set_integer(BerNode *node, s64 value, u8 *buffer) {
    s32 negative;
    u32 v;
    s32 owned;
    s32 n;
    s32 i;
    u8 *p;

    node->extra_flags &= ~4;
    if (value == 0) {
        ber_node_set(node, 0, 2, (s32)ber_integer_zero, 1, 0, 0);
        return 0;
    }
    negative = 0;
    if (value < 0) {
        negative = 1;
        v = -(s32)value;
    } else {
        v = (s32)value;
    }
    owned = 0;
    if (buffer == 0) {
        buffer = crypto_malloc(8);
        if (buffer == 0) {
            return 2;
        }
        owned = 1;
    }
    libc_memset(buffer, 0, 8);
    n = 1;
    p = buffer + 6;
    *p = v;
    while (v >= 0x80) {
        v >>= 8;
        p--;
        n++;
        *p = v;
    }
    for (i = 0; i < n; i++) {
        buffer[i] = p[i];
    }
    if (negative) {
        buffer[0] |= 0x80;
    }
    ber_node_set(node, 0, 2, (s32)buffer, n, 0, owned);
    return 0;
}
