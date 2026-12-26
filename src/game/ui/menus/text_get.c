/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 -fno-schedule-insns2 */
/* C from the PAL source src/pal/game/ui/menus/text_get.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    const char *text;
    s16 id;
    u8 pad06[10];
} TextEntry;

extern const TextEntry *message_table[];
extern const char str_paradox_err[12];
extern s32 message_index_find(s32 id);

/* Return the text for an entry ID or the default string. */
const char *text_get(s32 id)
{
    s32 index = message_index_find(id);
    const char *text = str_paradox_err;

    if (index >= 0) {
        text = message_table[0][index].text;
    }
    return text;
}
