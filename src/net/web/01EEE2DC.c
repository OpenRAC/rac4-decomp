/* cflags: -Os -G0 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x80];
    s32 f80;
};

s32 assert_fail(void *, s32);
extern Type1 *web_manager;
extern s32 D_0019C400[];

/* Returns the interface pointer at 0x80 of the web manager, asserting that it is set. */
s32 func_01EEE2DC(void) {
    if (web_manager == NULL) {
        assert_fail(D_0019C400, 0x96);
    }
    if (web_manager->f80 == 0) {
        assert_fail(D_0019C400, 0x97);
    }
    return web_manager->f80;
}
