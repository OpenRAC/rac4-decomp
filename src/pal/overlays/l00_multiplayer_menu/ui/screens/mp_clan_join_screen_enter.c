#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    void (*x80)(VObj *, s32, s32 *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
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
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    u8 padCC[0x240 - 0xCC];
    s32 x240;
    u8 pad244[0x264 - 0x244];
    u8 x264;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

extern State game_settings;
extern u8 mp_message_prompt_dispatch_enabled;
extern u8 mp_message_deferred_dispatch_enabled;
extern Glob *mp_session_pal;

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(Obj *);
extern s32 text_get(s32);
extern void mp_unread_message_icon_set(VObj *);
extern void mp_unread_message_label_set(VObj *);
extern int mp_clan_refresh(void *, int);

static inline void setv(Obj *p, s32 v) { p->x264 = v; }

void mp_clan_join_screen_enter(Obj *p) {
    s32 text[1];

    mp_screen_setup_frame_pal(p, 0x1C, 0xFFFFFFFF);
    if (game_settings.xBD == 4) {
        mp_gui_element_move_by(p->x240 | 0x1E, -0.01f, 0.0f);
    }
    p->xB8->x58->x20(p->xB8, 2, 0);
    text[0] = text_get(0x100F);
    p->xBC->x58->x80(p->xBC, 1, text);
    p->xBC->x58->x20(p->xBC, 3, 0);
    p->xBC->x58->x54(p->xBC, 0);
    p->xBC->x58->xA0(p->xBC, 1);
    mp_screen_set_image(p, 6, 1, 0x19, 0x18);
    mp_screen_set_image(p, 7, 2, 3, 0xFFFFFFFF);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xC4->x58->x20(p->xC4, 1, 0);
    mp_screen_start_widgets(p);
    if (game_settings.xBD == 3) {
        f32 s = 0.8f;
        p->xC4->x58->x48(p->xC4, s, s);
        p->xC8->x58->x48(p->xC8, s, s);
    }
    mp_clan_refresh((void *)mp_session_pal->x3C, 0);
    setv(p, 1);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(p->xB4);
    mp_unread_message_icon_set(p->xB0);
}
