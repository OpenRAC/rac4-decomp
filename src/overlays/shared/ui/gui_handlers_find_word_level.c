/* cflags: -O2 -G8 -Wuninitialized -ffunction-sections */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 type_id; void *handler; } Slot;
typedef struct { u8 pad[8]; Slot slot[8]; } Hash;
u8 gui_handlers_word_removed_marker = 0;

/* Looks key up in an 8-slot open-addressing table (key/value pairs at +8, probed from key & 7 with stride 0x13D573): its value, or null at an empty slot or after 8 probes. A value equal to &`gui_handlers_word_removed_marker` marks a removed slot and is skipped. */
void *gui_handlers_find_word_level(Hash *table, s32 type_id) {
    s32 probes = 0;
    void *removed = &gui_handlers_word_removed_marker;
    u32 i = type_id & 7;
    for (; probes < 8; probes++) {
        u32 j = i & 7;
        void *handler = table->slot[j].handler;
        if (handler == 0) {
            return 0;
        }
        if (table->slot[j].type_id == type_id && handler != removed) {
            return handler;
        }
        i += 0x13D573;
    }
    return 0;
}

#include "pal/word_insert.h"

/* Registers a handler for a type id in an 8-slot one-word setter table, probing from the id's
   low three bits. The return value comes from the shared insert macro: 1 when added. */
s32 gui_handlers_add_word_level(void *table, s32 type_id, s32 handler)
{
    PAL_WORD_INSERT_RETURN(table, type_id, handler, gui_handlers_word_removed_marker, gui_handlers_find_word_level)
}
