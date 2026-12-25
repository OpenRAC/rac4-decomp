/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x7F0];
    s32 f7F0;
};

s32 func_01EF0550(s32, s32);
s32 assert_fail(void *, s32);
extern s32 cookie_jar[];
extern s32 D_0019C500[];

/* Frees the cookie store to its heap and clears the global pointer. */
void func_01EF0378(Type1 *jar) {
    if (cookie_jar[0] == 0) {
        assert_fail(D_0019C500, 0x122);
    }
    func_01EF0550(jar->f7F0, cookie_jar[0]);
    cookie_jar[0] = 0;
}
