/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 -fno-schedule-insns2 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    const char *text;
    s16 id;
    u8 pad06[10];
} TextEntry;

extern const TextEntry *message_table[];
extern const char D_0021EF60[12];
extern s32 message_index_find(s32 id);

/* Return the text for an entry ID or the default string. */
const char *func_0045E850(s32 id)
{
    s32 index = message_index_find(id);
    const char *text = D_0021EF60;

    if (index >= 0) {
        text = message_table[0][index].text;
    }
    return text;
}
