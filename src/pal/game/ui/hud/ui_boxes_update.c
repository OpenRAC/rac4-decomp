#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct UiBox {
    f32 value;
    u8 unknown4[0x20];
    u8 target;
    u8 unknown25[3];
    f32 visibility;
    u8 secondaryTarget;
    u8 unknown2D[3];
    f32 secondary;
} UiBox;

extern u8 ui_full_screen_boxes[];
extern u8 ui_player_boxes[];
extern s32 gui_context_current_pal(void);
extern f32 ui_value_approach_quick(f32 *value, s32 target);
extern void ui_box_draw(s32 context, s32 entry);

/* Eases the fade values of the current context's four boxes and redraws those that changed. */
void ui_boxes_update(void)
{
    s32 i = 0;
    u32 offset = 0;
    s32 context = gui_context_current_pal();
    u32 contextOffset = (u32)context << 9;
    UiBox *standard = (UiBox *)ui_player_boxes;

    for (; i < 4; i++, standard++, offset += 0x34) {
        UiBox *box = (UiBox *)(contextOffset + (u32)standard);
        u8 first;
        s32 second;
        s32 third;

        if (context == 4) {
            box = (UiBox *)((u32)ui_full_screen_boxes + offset);
        }
        if (box->visibility == 0.0f && box->target == 0) {
            continue;
        }
        first = ui_value_approach_quick(&box->value, 1) != 0.0f;
        second = ui_value_approach_quick(&box->visibility, box->target) != 0.0f;
        first = (second | first) != 0;
        third = ui_value_approach_quick(&box->secondary, box->secondaryTarget) != 0.0f;
        if (third | first) {
            ui_box_draw(context, i);
        }
    }
}
