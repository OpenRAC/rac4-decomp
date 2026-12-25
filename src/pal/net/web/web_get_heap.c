/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[132];
    s32 f98;
};

s32 assert_fail(void *, s32);
extern Type1 *web_manager[];
extern s32 D_0019C480[];

s32 web_get_heap(void) {
    if (web_manager[0] == NULL) {
        assert_fail(D_0019C480, 109);
    }
    if (web_manager[0]->f98 == 0) {
        assert_fail(D_0019C480, 110);
    }
    return web_manager[0]->f98;
}
