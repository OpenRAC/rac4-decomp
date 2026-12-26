#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct MpWidget MpWidget;
typedef struct MpScreen MpScreen;
typedef struct MpWidgetVtable {
    u8 pad0[0x20];
    s32 (*set_state)(MpWidget *, s32, s32);
} MpWidgetVtable;
struct MpWidget {
    u8 pad0[0xC];
    MpScreen *screen;
    u8 pad10[0x58 - 0x10];
    MpWidgetVtable *vt;
};

typedef struct Item {
    s32 type;
} Item;

typedef struct MpScreenDesc {
    u8 pad0[0x44];
    s32 widget_count;
    Item *widgets[1];
} MpScreenDesc;

struct MpScreen {
    u8 pad0[0xAC];
    s32 widget_count;
    MpWidget *widgets[(0x244 - 0xB0) / 4];
    u8 *memory_end;
    s32 memory_used;
    u8 *memory_block;
};

extern void *placement_new(u32, void *);
extern MpWidget *mp_widget_construct(void *, MpScreenDesc *);
extern MpWidget *mp_label_construct(void *, MpScreenDesc *);
extern MpWidget *mp_toggle_row_construct(void *, MpScreenDesc *);
extern MpWidget *mp_choice_row_construct(void *, MpScreenDesc *);
extern MpWidget *mp_image_widget_construct(void *, MpScreenDesc *);
extern MpWidget *mp_sprite_widget_construct(void *, MpScreenDesc *);
extern MpWidget *mp_menu_construct(void *, MpScreenDesc *);
extern MpWidget *mp_list_box_construct(void *, MpScreenDesc *);
extern MpWidget *mp_spinner_construct(void *, MpScreenDesc *);
extern MpWidget *mp_text_line_construct(void *, MpScreenDesc *);
extern MpWidget *mp_slider_construct(void *, MpScreenDesc *);
extern MpWidget *mp_text_row_construct(void *, MpScreenDesc *);
extern MpWidget *mp_text_field_construct(void *, MpScreenDesc *);
extern MpWidget *mp_text_box_construct(void *, MpScreenDesc *);
extern s32 mp_screen_first_selectable_pal(MpScreen *);
extern void mp_screen_set_selection(MpScreen *, s32, s32);

/* Creates one widget per descriptor in the screen's memory block, choosing the widget class from
   the descriptor type, then selects the first selectable one. */
void mp_screen_create_widgets(MpScreen *screen, MpScreenDesc *desc) {
    u8 *cursor;
    void *p;
    MpWidget *w;
    s32 i;

    cursor = screen->memory_block;
    screen->widget_count = desc->widget_count;
    for (i = 0; i < screen->widget_count; i++) {
        if (desc->widgets[i]->type == -1) {
            p = placement_new(0x5C, cursor);
            cursor += 0x5C;
            w = mp_widget_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 0) {
            p = placement_new(0x60, cursor);
            cursor += 0x60;
            w = mp_label_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 1) {
            p = placement_new(0x74, cursor);
            cursor += 0x74;
            w = mp_toggle_row_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 2) {
            p = placement_new(0x14B0, cursor);
            cursor += 0x14B0;
            w = mp_choice_row_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 4) {
            p = placement_new(0x80, cursor);
            cursor += 0x80;
            w = mp_image_widget_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 2, 0);
        } else if (desc->widgets[i]->type == 3) {
            p = placement_new(0x7C, cursor);
            cursor += 0x7C;
            w = mp_sprite_widget_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 2, 0);
        } else if (desc->widgets[i]->type == 5) {
            p = placement_new(0x534, cursor);
            cursor += 0x534;
            w = mp_menu_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 7) {
            p = placement_new(0x10E98, cursor);
            w = mp_list_box_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
            cursor += 0x10E98;
        } else if (desc->widgets[i]->type == 8) {
            p = placement_new(0xAC, cursor);
            cursor += 0xAC;
            w = mp_spinner_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 6) {
            p = placement_new(0x60, cursor);
            cursor += 0x60;
            w = mp_text_line_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 2, 0);
        } else if (desc->widgets[i]->type == 9) {
            p = placement_new(0x80, cursor);
            cursor += 0x80;
            w = mp_slider_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 10) {
            p = placement_new(0x138, cursor);
            cursor += 0x138;
            w = mp_text_row_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 2, 0);
        } else if (desc->widgets[i]->type == 11) {
            p = placement_new(0x4A0, cursor);
            cursor += 0x4A0;
            w = mp_text_field_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        } else if (desc->widgets[i]->type == 12) {
            p = placement_new(0xF84, cursor);
            cursor += 0xF84;
            w = mp_text_box_construct(p, desc->widgets[i]);
            screen->widgets[i] = w;
            w->vt->set_state(w, 4, 0);
        }
        screen->widgets[i]->screen = screen;
    }
    screen->memory_end = cursor;
    screen->memory_used = cursor - screen->memory_block;
    mp_screen_set_selection(screen, mp_screen_first_selectable_pal(screen), 0);
}
