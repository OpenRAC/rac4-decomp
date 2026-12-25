#include "common.h"
#include "names/game.h"

typedef struct {
    s16 f0;
    u8 pad2[0x1A];
} Type1;

typedef struct {
    u8 pad0[0x148];
    s32 f148;
    u8 pad14C[0x24];
} Type2;

extern void map_mark_draw(s32, s32);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_context_current(void);
extern Type1 D_308460[];
extern Type2 D_308B80[];

// Updates UI slots sorted by priority bit from D_308460 and clears remaining slots.
void func_004ABF30(void) {
    s32 count;
    s32 mask;
    Type2 *state;
    s32 i;
    s32 j;
    s32 slot;
    s32 bit;
    s32 found;

    count = 0x3F;
    mask = 0;
    state = &D_308B80[gui_context_current()];
    gui_element_set_visible(0x7000E, 0);

    while (count > 0 && D_308460[count - 1].f0 == -1) {
        count--;
    }

    for (i = 0; i < count; i++) {
        if (D_308460[i].f0 != -1) {
            mask |= 1 << D_308460[i].f0;
        }
    }

    slot = 0;
    for (bit = 0x13; bit >= 0; bit--) {
        if ((mask >> bit) & 1) {
            found = 0;
            for (j = 0; j < count; j++) {
                if (D_308460[j].f0 == bit) {
                    if (j == state->f148) {
                        found = 1;
                    } else {
                        map_mark_draw(j, slot);
                        slot++;
                    }
                }
            }
            if (found != 0) {
                map_mark_draw(state->f148, slot);
                slot++;
            }
        }
    }

    while (slot < 0x40) {
        gui_element_set_visible((slot << 3) + 0x70010, 0);
        slot++;
    }
}
