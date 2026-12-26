/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    s32 visible;
    s32 highlighted;
    u8 pad14[0x1C];
    f32 duration;
} Display;

typedef struct {
    u8 pad0[0xAC];
    Display *display;
} Object;

typedef struct {
    u8 pad0[0x32];
    u8 disabled;
} Options;

extern Options *match_rules;
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 gui_element_exists(u32);
extern s32 quick_select_clear_weapon_override_level(s32);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern void *weapon_def_get(s32, s32);
extern s32 gui_element_set_image_index_level(s32, u32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 gui_element_apply_anim_frame(u32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_alpha_level(u32, f32);

/* Center the active display icons in rows and hide the unused entries. */
void weapon_pickup_hud_layout(Object *obj, s32 index)
{
    Display *d = obj->display;
    s32 count = 0;
    s32 used = 0;
    s32 saved = gui_context_current();
    s32 i, mode, width, columns;
    f32 centerX, centerY, left, x, y;

    gui_context_select(index);
    if (!gui_element_exists(0x1D0000)) {
        gui_context_select(saved);
        return;
    }
    {
        for (i = 2; i < 20; i++) {
            if (i == 13 || i == 14 || i == 18 || i == 19) continue;
            count += (d->visible >> i) & 1;
        }
    }
    if (!count) {
        gui_context_select(saved);
        return;
    }
    d->duration = 6.0f;
    mode = quick_select_clear_weapon_override_level(index);
    width = mode == 4 ? 4 : 8;
    columns = count;
    if (columns > width) columns = width;
    centerX = 0.5f;
    centerY = 0.4f;
    if (mode == 4) centerX = 0.25f;
    if (mode == 3 || mode == 4) centerY = 0.3f;
    y = centerY;
    left = centerX - ((columns - 1) * 0.05f + (columns - 1) * 0.005f) * 0.5f;
    x = left;
    for (i = 2; i < 20; i++) {
        if (i == 13 || i == 14 || i == 18 || i == 19) continue;
        if ((d->visible >> i) & 1) {
            gui_element_set_position_mp_menu(0x1D0001 + used, x, y);
            gui_element_set_image_index_level(0x1D0001 + used, *(u16 *)((u8 *)weapon_def_get(i, 0) + 0x36));
            if (((d->highlighted >> i) & 1) && !match_rules->disabled)
                gui_element_set_color_level(0x1D0001 + used, 0x80734C00);
            else
                gui_element_set_color_level(0x1D0001 + used, 0x80D0D0D0);
            gui_element_apply_anim_frame(0x1D0001 + used, 1);
            gui_element_set_visible(0x1D0001 + used, 1);
            gui_element_set_alpha_level(0x1D0001 + used, 1.0f);
            used++;
            if (used % width == 0) {
                x = left;
                y += 0.07166651f;
            } else {
                x += 0.055f;
            }
        }
    }
    while (used < 20) {
        gui_element_set_visible(0x1D0001 + used, 0);
        used++;
    }
    gui_context_select(saved);
}
