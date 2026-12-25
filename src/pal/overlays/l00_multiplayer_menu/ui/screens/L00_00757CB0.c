#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
extern s32 D_001719D0[];
extern u8 D_00221490[];
s32 D_00221494 = 0;

extern void func_L00_007697C0(s32 id);
extern s32 func_0045E850(s32 id);
extern s32 func_L00_0071D890(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 libc_strlen(char *);
extern void func_L00_0071F750(Menu *, s32, s32);
extern void mp_profile_editor_edit_name(Menu *);
extern void func_L00_00758748(Menu *);
extern void func_L00_00757F50(s32);

// Login check of the multiplayer menu: without a connection (D_001719D0 != 2) shows message 0x19D;
// an empty name (text 0x1B9D) or a required but empty password (0x1B9E) shows an error and
// focuses the field; otherwise asks text 0x2EB4/0x1031 and on 1 runs func_L00_00757F50(10) with
// D_00221494 = 6. Returns 1 only then.
s32 func_L00_00757CB0(Menu *m) {
    char *name;
    char *pw;
    s32 need;
    s32 ok;
    s32 ctx;
    u8 *box;
    s32 text;
    s32 c2;

    ok = 0;
    if (D_001719D0[0] != 2) {
        box = D_00221490;
        ctx = mp_menu_manager;
        func_L00_0071D890(ctx, (s32)box, func_0045E850(0x19D), 4, 0.6f, 0, 1, 0);
    } else {
        name = m->xB0->vt->fF4(m->xB0);
        pw = m->xCC->vt->fF4(m->xCC);
        need = m->xC8->vt->f78(m->xC8);
        if (libc_strlen(name) == 0) {
            func_L00_0071F750(m, 0, 0);
            text = func_0045E850(0x1B9D);
            func_L00_0071D890(mp_menu_manager, (s32)D_00221490, text, 4, 0.6f, 0, 0, 0);
            mp_profile_editor_edit_name(m);
        } else if (need != 0 && libc_strlen(pw) == 0) {
            func_L00_0071F750(m, 7, 0);
            text = func_0045E850(0x1B9E);
            func_L00_0071D890(mp_menu_manager, (s32)D_00221490, text, 4, 0.6f, 0, 0, 0);
            func_L00_00758748(m);
        } else {
            func_L00_007697C0(0x6F);
            text = func_0045E850(0x1031);
            c2 = mp_menu_manager;
            if (func_L00_0071D890(c2, func_0045E850(0x2EB4), text, 0x103, 0.6f, 0, 1, 0) == 1) {
                ok = 1;
                func_L00_00757F50(10);
                D_00221494 = 6;
                func_L00_007697C0(0x70);
            } else {
                func_L00_007697C0(0x71);
            }
        }
    }
    return ok;
}
