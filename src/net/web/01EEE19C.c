/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x98];
    s32 f98;
};

s32 assert_fail(void *, s32);
extern Type1 *web_manager[];
extern s32 D_0019C400[];

/* Returns the interface pointer at 0x98 of the web manager, asserting that it is set. */
s32 func_01EEE19C(void) {
    if (web_manager[0] == NULL) {
        assert_fail(D_0019C400, 0x74);
    }
    if (web_manager[0]->f98 == 0) {
        assert_fail(D_0019C400, 0x75);
    }
    return web_manager[0]->f98;
}
