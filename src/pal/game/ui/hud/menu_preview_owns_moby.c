/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Type1 Type1;

typedef struct {
    u8 pad[0xB8];
    Type1 *slots[4];
} MenuSlots;

extern MenuSlots menu_preview;

s32 menu_preview_owns_moby(Type1 *item)
{
    s32 i;

    if (!item)
        return 0;
    for (i = 0; i < 4; i++) {
        if (menu_preview.slots[i] == item)
            return 1;
    }
    return 0;
}
