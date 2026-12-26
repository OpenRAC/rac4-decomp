#include "common.h"
#include "pal/global_0021DE54.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x18];
    void (*f18)(Obj *, s32);
    u8 pad1C[0x78 - 0x1C];
    s32 (*f78)(Obj *);
    u8 pad7C[0xA4 - 0x7C];
    void (*fA4)(Obj *, s32);
    s32 (*fA8)(Obj *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*fC0)(Obj *);
    u8 padC4[0xD0 - 0xC4];
    void (*fD0)(Obj *, s32);
    void (*fD4)(Obj *, s32);
    u8 padD8[0x144 - 0xD8];
    s32 (*f144)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Inner {
    u8 pad0[4];
    s32 x4;
} Inner;

typedef struct Menu {
    u8 pad0[0xB4];
    Obj *xB4;
    Obj *xB8;
    Obj *xBC;
    Obj *xC0;
    u8 padC4[4];
    Obj *xC8;
    u8 padCC[0xD8 - 0xCC];
    Obj *xD8;
    u8 padDC[0xEC - 0xDC];
    Inner *xEC;
    u8 padF0[0x230 - 0xF0];
    s32 x230;
    u8 pad234[0x26C - 0x234];
    s32 x26C[5];
} Menu;

typedef struct Net {
    u8 pad0[8];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
} Net;

typedef struct Slot {
    u8 x4;
    u8 x5;
    u8 pad6[2];
    s32 x8;
} Slot;

typedef struct Room {
    u8 pad0[4];
    Slot slots[7];
    u8 pad3C[4];
    u8 x40;
    u8 pad41[0x1E0 - 0x41];
} Room;

typedef struct Ctx {
    u8 pad0[0x108];
    Obj *x108;
} Ctx;

typedef struct Flags {
    u8 pad0[0x1A0];
    s32 x1A0;
} Flags;

extern Net memcard_state_pal;
extern Room mp_profile_records[];
extern u32 mp_skin_unlock_flags[];
extern s32 mp_unlockable_skin_ids[];
s32 mp_edited_profile_index = 0;
s32 D_0022147C = 0;
s32 D_00221494 = 0;
Ctx *mp_menu_manager = 0;
Flags *first_player_pad = 0;

extern void memcard_screen_set_state(s32);
extern void mp_profile_editor_check_cheat_codes(Menu *);
extern void mp_profile_editor_refresh(Menu *);
extern s32 mp_profile_editor_activate_field(Menu *);
extern s32 mp_profile_editor_try_login(Menu *);
extern s32 func_L00_00757C28(Menu *);
extern void mp_profile_editor_edit_password(Menu *);
extern s32 mp_screen_input_selected_widget(Menu *, s32);

s32 mp_profile_editor_handle_input(Menu *m, s32 *msg) {
    s32 i;
    s32 j;
    s32 *p;
    Obj *o;
    Room *r;
    s32 k;

    if ((D_0022147C != 0 && memcard_state_pal.x8 == 2 && memcard_state_pal.x14 != 0) ||
        (memcard_state_pal.x8 == 2 && memcard_state_pal.x10 != 0)) {
        o = mp_menu_manager->x108;
        if (o->vt->f144(o) == 0x1E) {
            D_0022147C = 0;
            D_00221494 = 7;
            return 1;
        }
        memcard_state_pal.x10 = 0;
        memcard_screen_set_state(0xB);
    }
    if (mp_edited_profile_index != -1 && (first_player_pad->x1A0 & 1)) {
        mp_profile_editor_check_cheat_codes(m);
        mp_profile_editor_refresh(m);
        return 1;
    }
    p = m->x26C;
    for (j = 0; j < 5; j++) {
        if (p[j] != -2) {
            p[j] = 0;
        }
    }
    if (mp_edited_profile_index != -1) {
        for (i = 0; i < 5; i++) {
            if (mp_profile_records[mp_edited_profile_index].x40 & mp_skin_unlock_flags[i]) {
                p[i] = -2;
                m->xD8->vt->fD0(m->xD8, mp_unlockable_skin_ids[i]);
            }
        }
    }
    if (m->xB4->vt->fC0(m->xB4) != 0) {
        r = &mp_profile_records[mp_edited_profile_index];
        k = m->xB4->vt->fA8(m->xB4);
        m->xB8->vt->fA4(m->xB8, r->slots[k].x5);
        m->xBC->vt->fA4(m->xBC, r->slots[k].x4);
        m->xC0->vt->fD4(m->xC0, r->slots[k].x8);
    }
    mp_profile_editor_refresh(m);
    switch (*msg) {
    case 7:
        if (mp_profile_editor_activate_field(m) != 0) {
            return 1;
        }
        break;
    case 6:
        if (m->xEC->x4 == 3) {
            break;
        }
        if (mp_profile_editor_try_login(m) != 0) {
            return 1;
        }
        break;
    case 5:
        if (func_L00_00757C28(m) != 0) {
            return 1;
        }
        break;
    case 3:
    case 4:
        if (m->x230 != 6) {
            break;
        }
        m->xC8->vt->f18(m->xC8, *msg);
        if (m->xC8->vt->f78(m->xC8) != 0) {
            mp_profile_editor_edit_password(m);
        }
        return 1;
    }
    return mp_screen_input_selected_widget(m, *msg) != 0;
}
