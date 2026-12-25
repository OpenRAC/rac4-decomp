/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x88];
    s32 f88;
};

s32 assert_fail(void *, s32);
extern Type1 *web_manager;
extern s32 D_0019C400[];

/* Returns the interface pointer at 0x88 of the web manager, asserting that it is set. */
s32 func_01EEE39C(void) {
    Type1 *p;
    p = web_manager;
    if (p == NULL) {
        assert_fail(D_0019C400, 0xA4);
    }
    p = web_manager;
    if (p->f88 == 0) {
        assert_fail(D_0019C400, 0xA5);
    }
    p = web_manager;
    return p->f88;
}
