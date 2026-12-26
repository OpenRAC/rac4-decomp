#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE8 - 0x58];
    void (*xE8)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    u8 padBC[0xC0 - 0xBC];
    VObj *xC0;
    VObj *xC4;
    u8 padC8[0x240 - 0xC8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 x264;
    u8 pad265[0x268 - 0x265];
    s32 x268;
    u8 pad26C[0x274 - 0x26C];
    u8 x274;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

extern u8 language_setting[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern Glob *mp_session_pal;

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(Obj *);
extern s32 text_get(s32);
extern void mp_unread_message_icon_set(VObj *);
extern void mp_unread_message_label_set(VObj *);
extern int mp_clan_refresh(void *, int);

void mp_clan_message_screen_enter(Obj *p) {
    mp_screen_setup_frame_pal(p, 0x14, 0xFFFFFFFF);
    if (language_setting[0] == 4) {
        mp_gui_element_move_by(p->x240 | 0x16, -0.01f, 0.0f);
    }
    mp_screen_set_image(p, 0, 1, 9, 0xA);
    mp_screen_set_image(p, 1, 2, 3, 0xFFFFFFFF);
    gui_element_set_visible(p->x240 | 0x10, 0);
    gui_element_set_visible(p->x240 | 0x11, 0);
    gui_element_set_visible(p->x240 | 0xF, 0);
    mp_screen_start_widgets(p);
    p->xB8->x58->xE8(p->xB8, text_get(0x1010));
    p->xB8->x58->x20(p->xB8, 3, 0);
    p->xB8->x58->x54(p->xB8, 0);
    p->xC4->x58->xE8(p->xC4, 0);
    p->xC0->x58->x20(p->xC0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set(p->xB0);
    mp_unread_message_label_set(p->xB4);
    p->x268 = 0;
    p->x260 = 0;
    mp_clan_refresh((void *)mp_session_pal->x3C, 0);
    p->x264 = 1;
    p->x274 = 0;
}
