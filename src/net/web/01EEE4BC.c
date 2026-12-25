/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xA0];
    s32 fA0;
};

void assert_fail(void *, s32);
extern Type1 *web_manager;
extern s32 D_0019C400[];

/* Returns the interface pointer at 0xA0 of the web manager, asserting that it is set. */
s32 func_01EEE4BC(void) {
    Type1 *p;
    if (web_manager == NULL) {
        assert_fail(D_0019C400, 0xB9);
    }
    p = web_manager;
    if (p->fA0 == 0) {
        assert_fail(D_0019C400, 0xBA);
    }
    p = web_manager;
    return p->fA0;
}
