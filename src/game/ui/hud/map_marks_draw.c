#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s16 kind;
    u8 pad2[0x1A];
} MapMark;

typedef struct {
    u8 pad0[0x148];
    s32 focused_mark;
    u8 pad14C[0x24];
} MapView;

extern void map_mark_draw(s32, s32);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_context_current(void);
extern MapMark map_marks_short[];
extern MapView map_views_short[];

// Updates UI slots sorted by priority bit from `map_marks_short` and clears remaining slots.
void map_marks_draw(void) {
    s32 count;
    s32 mask;
    MapView *state;
    s32 i;
    s32 j;
    s32 slot;
    s32 bit;
    s32 found;

    count = 0x3F;
    mask = 0;
    state = &map_views_short[gui_context_current()];
    gui_element_set_visible(0x7000E, 0);

    while (count > 0 && map_marks_short[count - 1].kind == -1) {
        count--;
    }

    for (i = 0; i < count; i++) {
        if (map_marks_short[i].kind != -1) {
            mask |= 1 << map_marks_short[i].kind;
        }
    }

    slot = 0;
    for (bit = 0x13; bit >= 0; bit--) {
        if ((mask >> bit) & 1) {
            found = 0;
            for (j = 0; j < count; j++) {
                if (map_marks_short[j].kind == bit) {
                    if (j == state->focused_mark) {
                        found = 1;
                    } else {
                        map_mark_draw(j, slot);
                        slot++;
                    }
                }
            }
            if (found != 0) {
                map_mark_draw(state->focused_mark, slot);
                slot++;
            }
        }
    }

    while (slot < 0x40) {
        gui_element_set_visible((slot << 3) + 0x70010, 0);
        slot++;
    }
}
