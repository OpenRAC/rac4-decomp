/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **select_tag_module;
extern s32 D_001703B0[];

/* Returns the single select tag module, creating it on first use. */
void **select_tag_module_get(void) {
    void **module;

    if (select_tag_module == NULL) {
        module = func_01EF3654(4);
        *module = D_001703B0;
        select_tag_module = module;
    }
    return select_tag_module;
}
