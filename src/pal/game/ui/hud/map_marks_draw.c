#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} Slot;

typedef struct {
    u8 pad0[0x148];
    s32 unk148;
    s32 flags;
    u8 pad150[0x20];
} Player;

extern Slot map_marks[64];
extern Player map_views[];

extern s32 gui_context_current(void);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern void map_mark_draw(s32 slot, s32 row);

/* Lists the used slots of `map_marks` by id, from id 0x13 down to 0 (the player's own slot last within an id),
 * one row each through `map_mark_draw`, then hides the rows left over up to 64. */
void map_marks_draw(void)
{
    s32 ctx = gui_context_current();
    Player *player = &map_views[ctx];
    s32 count = 0x3F;
    s32 mask = 0;
    s32 row;
    s32 id;
    s32 i;
    s32 j;

    gui_element_set_visible(0x7000E, 0);
    while (count > 0 && map_marks[count - 1].id == -1) {
        count--;
    }
    for (j = 0; j < count; j++) {
        if (map_marks[j].id != -1) {
            mask |= 1 << map_marks[j].id;
        }
    }
    row = 0;
    for (id = 0x13; id >= 0; id--) {
        if ((mask >> id) & 1) {
            s32 own = 0;

            for (i = 0; i < count; i++) {
                if (map_marks[i].id == id) {
                    if (i == player->unk148) {
                        own = 1;
                    } else {
                        map_mark_draw(i, row);
                        row++;
                    }
                }
            }
            if (own) {
                map_mark_draw(player->unk148, row++);
            }
        }
    }
    for (; row < 0x40; row++) {
        gui_element_set_visible(0x70010 + row * 8, 0);
    }
}
