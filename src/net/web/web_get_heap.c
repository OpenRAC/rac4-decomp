/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x84];
    s32 f84;
};

extern Type1 *web_manager[];
extern char D_0019C400[];

/* Returns the web interface's heap, asserting that the manager and the heap exist. */
s32 web_get_heap(void) {
    if (web_manager[0] == NULL) {
        assert_fail(D_0019C400, 0x6D);
    }
    if (web_manager[0]->f84 == 0) {
        assert_fail(D_0019C400, 0x6E);
    }
    return web_manager[0]->f84;
}
