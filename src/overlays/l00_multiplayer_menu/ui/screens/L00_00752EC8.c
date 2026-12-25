#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x78];
    s32 (*f78)(Obj *);
    u8 pad7C[0xF4 - 0x7C];
    char *(*fF4)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Menu {
    u8 pad0[0xB0];
    Obj *xB0;
    u8 padB4[0xC8 - 0xB4];
    Obj *xC8;
    Obj *xCC;
} Menu;

extern s32 mp_menu_manager;
extern s32 D_00171950[];
extern u8 D_002213D0[];
s32 D_002213D4 = 0;

extern void func_L00_007647B0(s32 id);
extern s32 text_get(s32 id);
extern s32 mp_menu_show_message_box(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 libc_strlen(char *);
extern void mp_screen_set_selection(Menu *, s32, s32);
extern void mp_profile_editor_edit_name(Menu *);
extern void func_L00_00753930(Menu *);
extern void func_L00_00753168(s32);

// Login check of the multiplayer menu: without a connection (D_00171950 != 2) shows message 0x19D;
// an empty name (text 0x1B9D) or a required but empty password (0x1B9E) shows an error and
// focuses the field; otherwise asks text 0x2EB4/0x1031 and on 1 runs func_L00_00753168(10) with
// D_002213D4 = 6. Returns 1 only then.
s32 func_L00_00752EC8(Menu *m) {
    char *name;
    char *pw;
    s32 need;
    s32 ok;
    s32 ctx;
    u8 *box;
    s32 text;
    s32 c2;

    ok = 0;
    if (D_00171950[0] != 2) {
        box = D_002213D0;
        ctx = mp_menu_manager;
        mp_menu_show_message_box(ctx, (s32)box, text_get(0x19D), 4, 0.6f, 0, 1, 0);
    } else {
        name = m->xB0->vt->fF4(m->xB0);
        pw = m->xCC->vt->fF4(m->xCC);
        need = m->xC8->vt->f78(m->xC8);
        if (libc_strlen(name) == 0) {
            mp_screen_set_selection(m, 0, 0);
            text = text_get(0x1B9D);
            mp_menu_show_message_box(mp_menu_manager, (s32)D_002213D0, text, 4, 0.6f, 0, 0, 0);
            mp_profile_editor_edit_name(m);
        } else if (need != 0 && libc_strlen(pw) == 0) {
            mp_screen_set_selection(m, 7, 0);
            text = text_get(0x1B9E);
            mp_menu_show_message_box(mp_menu_manager, (s32)D_002213D0, text, 4, 0.6f, 0, 0, 0);
            func_L00_00753930(m);
        } else {
            func_L00_007647B0(0x6F);
            text = text_get(0x1031);
            c2 = mp_menu_manager;
            if (mp_menu_show_message_box(c2, text_get(0x2EB4), text, 0x3, 0.6f, 0, 1, 0) == 1) {
                ok = 1;
                func_L00_00753168(10);
                D_002213D4 = 6;
                func_L00_007647B0(0x70);
            } else {
                func_L00_007647B0(0x71);
            }
        }
    }
    return ok;
}
