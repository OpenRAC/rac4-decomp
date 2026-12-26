#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct WidgetVtbl {
    u8 pad0[0x78];
    s32 (*f78)(Obj *);
    u8 pad7C[0xF4 - 0x7C];
    char *(*get_text)(Obj *);
} WidgetVtbl;
struct Obj {
    u8 pad0[0x58];
    WidgetVtbl *vt;
};

typedef struct Menu {
    u8 pad0[0xB0];
    Obj *name_field;
    u8 padB4[0xC8 - 0xB4];
    Obj *xC8;
    Obj *password_field;
} Menu;

extern s32 mp_menu_manager;
extern s32 memcard_card_type[];
extern u8 mp_profile_empty_text[];
s32 D_00221494 = 0;

extern void mp_menu_play_sound(s32 id);
extern s32 text_get(s32 id);
extern s32 mp_menu_show_message_box_pal(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 libc_strlen(char *);
extern void mp_screen_set_selection(Menu *, s32, s32);
extern void mp_profile_editor_edit_name(Menu *);
extern void mp_profile_editor_edit_password(Menu *);
extern void func_L00_00757F50(s32);

// Login check of the multiplayer menu: without a connection (`memcard_card_type` != 2) shows message 0x19D;
// an empty name (text 0x1B9D) or a required but empty password (0x1B9E) shows an error and
// focuses the field; otherwise asks text 0x2EB4/0x1031 and on 1 runs func_L00_00757F50(10) with
// D_00221494 = 6. Returns 1 only then.
s32 mp_profile_editor_try_login(Menu *m) {
    char *name;
    char *pw;
    s32 need;
    s32 ok;
    s32 ctx;
    u8 *box;
    s32 text;
    s32 c2;

    ok = 0;
    if (memcard_card_type[0] != 2) {
        box = mp_profile_empty_text;
        ctx = mp_menu_manager;
        mp_menu_show_message_box_pal(ctx, (s32)box, text_get(0x19D), 4, 0.6f, 0, 1, 0);
    } else {
        name = m->name_field->vt->get_text(m->name_field);
        pw = m->password_field->vt->get_text(m->password_field);
        need = m->xC8->vt->f78(m->xC8);
        if (libc_strlen(name) == 0) {
            mp_screen_set_selection(m, 0, 0);
            text = text_get(0x1B9D);
            mp_menu_show_message_box_pal(mp_menu_manager, (s32)mp_profile_empty_text, text, 4, 0.6f, 0, 0, 0);
            mp_profile_editor_edit_name(m);
        } else if (need != 0 && libc_strlen(pw) == 0) {
            mp_screen_set_selection(m, 7, 0);
            text = text_get(0x1B9E);
            mp_menu_show_message_box_pal(mp_menu_manager, (s32)mp_profile_empty_text, text, 4, 0.6f, 0, 0, 0);
            mp_profile_editor_edit_password(m);
        } else {
            mp_menu_play_sound(0x6F);
            text = text_get(0x1031);
            c2 = mp_menu_manager;
            if (mp_menu_show_message_box_pal(c2, text_get(0x2EB4), text, 0x103, 0.6f, 0, 1, 0) == 1) {
                ok = 1;
                func_L00_00757F50(10);
                D_00221494 = 6;
                mp_menu_play_sound(0x70);
            } else {
                mp_menu_play_sound(0x71);
            }
        }
    }
    return ok;
}
