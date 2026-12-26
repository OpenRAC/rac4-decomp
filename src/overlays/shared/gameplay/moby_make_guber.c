/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *moby_guber_alloc_kind_6(void *);
extern void *moby_get_class_table(void *);
extern u32 moby_array_end[];

/* from rac3-decomp's func_L39_0066C828 */
s32 moby_make_guber(void *src) {
    if ((u32)src < moby_array_end[0]) {
        return (s32)moby_guber_alloc_kind_6(src);
    }
    return (*(s32 (**)(void *))((u8 *)moby_get_class_table(src) + 4))(src);
}
