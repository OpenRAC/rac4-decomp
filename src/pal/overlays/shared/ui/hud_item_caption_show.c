#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 flags;
    u8 pad4[0x10 - 0x4];
    s8 name[0xD4 - 0x10];
    f32 scale;
    u8 padD8[0xEC - 0xD8];
} HudCaptionSlot;

typedef struct {
    f32 x0;
    f32 scale;
} Type2;

extern HudCaptionSlot hud_indicator_slots[];
extern Type2 D_003ADF18[];
extern f32 D_003ADF00[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern const char *text_get(s32 id);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 ui_player_get_layout_ntsc(u32 index);
extern s32 gui_element_set_text_level(s32 handle, u32 value);
extern s32 gui_element_get_text_size_level(s32 handle, float *a, float *b);
extern s32 gui_element_set_scale_level(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_alpha_level(u32 id, f32 amount);

/* Under context index, format the entry's name from the id string, flag it, set its scale from the table,
   then place handles 0xE0004..0xE0006 at the name's position and give them full amount; restore the context. */
void hud_item_caption_show(s32 index, s32 id, s32 arg) {
    f32 x;
    f32 y;
    s32 saved = gui_context_current();

    gui_context_select(index);
    libc_sprintf(hud_indicator_slots[index].name, (s8 *)text_get(id), arg);
    hud_indicator_slots[index].flags |= 2;
    hud_indicator_slots[index].scale = D_003ADF18[ui_player_get_layout_ntsc(index)].scale;
    x = 0.0f;
    y = 0.0f;
    gui_element_set_text_level(0xE0004, 0);
    gui_element_set_text_level(0xE0004, (u32)hud_indicator_slots[index].name);
    gui_element_get_text_size_level(0xE0004, &x, &y);
    gui_element_set_scale_level(0xE0004, D_003ADF00[ui_player_get_layout_ntsc(index)], y);
    gui_element_set_scale_level(0xE0005, x + 0.045f, y + 0.03f);
    gui_element_set_scale_level(0xE0006, x + 0.045f, y + 0.03f);
    gui_element_set_alpha_level(0xE0004, 1.0f);
    gui_element_set_alpha_level(0xE0005, 1.0f);
    gui_element_set_alpha_level(0xE0006, 1.0f);
    gui_context_select(saved);
}
