#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*setState)(Widget *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*f54)(Widget *, s32);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj {
    u8 pad0[0xB0];
    Widget *xB0;
    u8 padB4[4];
    Widget *xB8;
    Widget *xBC;
    Widget *xC0;
    Widget *xC4;
    Widget *xC8;
    Widget *xCC;
    Widget *xD0;
    Widget *xD4;
    Widget *xD8;
    Widget *xDC;
    u8 padE0[0x240 - 0xE0];
    s32 x240;
    u8 pad244[0x2E0 - 0x244];
    u8 x2E0;
    u8 pad2E1[7];
    u8 x2E8;
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

extern u8 online_session_state_pal[];
extern s32 saved_local_player_count;
extern u8 *mp_menu_manager;
extern u8 D_002216A0[];
extern u8 mp_profile_editor_was_opened;
u8 mp_profile_menu_online_shown = 0;

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_screen_set_image(Obj *, s32, s32, s32, s32);
extern void mp_screen_start_widgets(Obj *);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern void gui_element_set_visible(s32, s32);

void mp_profile_menu_enter(Obj *self) {
    Pair arr[1];
    u32 i;
    u8 *d = online_session_state_pal;

    *(s32 *)(d + 0x258) = 0;
    *(s32 *)(d + 0x25C) = 0;
    saved_local_player_count = 1;
    *(s32 *)(mp_menu_manager + 0x60) = 1;
    *(s32 *)(d + 0x14) = 1;
    mp_screen_setup_frame_pal(self, 0x15, 0xFFFFFFFF);
    *(Bytes8 *)&arr[0] = *(Bytes8 *)D_002216A0;
    for (i = 0; i < 1; i++) {
        gui_element_set_text_level_pal(self->x240 | arr[i].a, arr[i].b);
    }
    self->xB0->vt->setState(self->xB0, 2, 0);
    self->xB8->vt->setState(self->xB8, 2, 0);
    self->xBC->vt->setState(self->xBC, 2, 0);
    self->xC0->vt->setState(self->xC0, 2, 0);
    self->xC4->vt->setState(self->xC4, 2, 0);
    self->xC8->vt->setState(self->xC8, 2, 0);
    self->xCC->vt->setState(self->xCC, 2, 0);
    self->xD0->vt->f54(self->xD0, 0);
    self->xD0->vt->setState(self->xD0, self->x2E0 ? 2 : 1, 0);
    self->xD4->vt->f54(self->xD4, 0);
    self->xD8->vt->f54(self->xD8, 0);
    self->xDC->vt->f54(self->xDC, 0);
    self->xDC->vt->setState(self->xDC, 2, 0);
    mp_screen_set_image(self, 0x45, 1, 0x13, 0x14);
    gui_element_set_visible(self->x240 | 0x12, 1);
    mp_screen_start_widgets(self);
    mp_profile_editor_was_opened = 0;
    self->x2E8 = 0;
    mp_profile_menu_online_shown = 0;
}
