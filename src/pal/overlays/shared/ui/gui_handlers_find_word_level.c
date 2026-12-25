/* cflags: -O2 -G8 -Wuninitialized -ffunction-sections */
#include "pal/word_insert.h"
#include "names/pal/levels.h"

/* Address-only marker; its checked initial byte is zero. */
u8 D_0022348D = 0;

/* `gui_handlers_find_word_level` is src/overlays/shared/ui/gui_handlers_find_word_level.c's func_L00_0069FFF0 on PAL. */
s32 gui_handlers_find_word_level(void *table, s32 key);

s32 gui_handlers_add_word_level(void *table, s32 type_id, s32 handler)
{
    PAL_WORD_INSERT_RETURN(table, type_id, handler, D_0022348D, gui_handlers_find_word_level)
}
