/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls -Wa,-G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    u8 pad0[0x8C];
    s32 f8C;
} Type1;

void assert_fail(s32 *, s32);
extern Type1 *web_manager;
extern s32 D_0019C400[];

/* Returns the interface pointer at 0x8C of the web manager, asserting that it is set. */
s32 func_01EEE45C(void)
{
    Type1 *p;
    if (web_manager == NULL) {
        assert_fail(D_0019C400, 0xB2);
    }
    p = web_manager;
    if (p->f8C == 0) {
        assert_fail(D_0019C400, 0xB3);
    }
    p = web_manager;
    return p->f8C;
}
