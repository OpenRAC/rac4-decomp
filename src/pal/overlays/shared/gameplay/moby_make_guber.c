#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u32 moby_array_end;
extern s32 moby_guber_alloc_kind_6(void *src);
extern u8 *moby_get_class_table(void *src);

/* PAL: from rac3-decomp's func_L39_0066C828 */
s32 moby_make_guber(void *src) {
    if ((u32)src < moby_array_end) {
        return moby_guber_alloc_kind_6(src);
    }
    return (*(s32 (**)(void *))(moby_get_class_table(src) + 4))(src);
}
