/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/menu_handoff.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

s32 mp_edited_profile_index = 0;
s32 D_0022147C = 0;

/* Restores the profile table from its saved copy, then selects which profile the editor works on
   and stores a second flag used by its input handling. */
void mp_profile_editor_set_profile(s32 profile_index, s32 flag) {
    mp_profile_records_restore();
    mp_edited_profile_index = profile_index;
    D_0022147C = flag;
}

extern s32 memcard_state_pal[];
s32 D_L00_00221494 = 0;

s32 gui_manager_set_page_skip_draw_frames(s32);

/* When card word +8 is 2, open menu page 7 and invoke the object callback; always publish mode 2. */
void func_L00_00757640(PalMenuHandoffChild *obj) {
    s32 mode;
    s32 page;
    s32 *slot;

    mode = 2;
    if (memcard_state_pal[2] == mode) {
        gui_manager_set_page_skip_draw_frames(0xA);
        game_state_request(0x10, 1, 3, 0, 0);
        page = 7;
        slot = &frontend_return_screen_l00;
        *slot = page;
        obj->methods->refresh(obj);
    }
    D_L00_00221494 = mode;
}

extern u8 D_0021F50C;

void mp_profiles_save_backup(void);
s32 mp_menu_play_sound(s32);

/* Mark the selected 0x1E0 record, open menu page 6, play 0x72 and clear the posted mode. */
void mp_profile_editor_save_and_close(PalMenuHandoffChild *obj) {
    PalMenuHandoffRecord *rec;
    s32 index;
    PalMenuHandoffMethods *methods;
    s32 *slot;

    index = mp_edited_profile_index;
    rec = &mp_profile_records[index];
    rec->fDC = 1;
    if ((rec->f40 & 1) == 0) {
        rec->f2D = 0;
    }
    mp_profiles_save_backup();
    D_0021F50C = 0;
    game_state_request(0x10, 1, 1, 0, 0);
    slot = &frontend_return_screen_l00;
    *slot = 6;
    methods = obj->methods;
    methods->refresh(obj);
    mp_menu_play_sound(0x72);
    D_L00_00221494 = 0;
}

extern void mp_profile_editor_reset_profile(void *);
extern void mp_profile_editor_reload_profile(void *);
extern s32 mp_profile_editor_handle_input(void *, s32 *);
extern s32 mp_profile_editor_leave(void *);
extern void mp_screen_set_hint(void *, u32);

/* Dispatch the current menu page and update the selected slot. */
s32 mp_profile_editor_update(u8 *obj, s32 arg1) {
    s32 result;
    s32 slot;
    u8 *entry;
    u8 *inner;

    result = 0;
    switch (D_L00_00221494) {
    case 0:
        mp_profile_editor_reset_profile(obj);
        break;
    case 1:
        func_L00_00757640((PalMenuHandoffChild *)obj);
        break;
    case 2:
        mp_profile_editor_reload_profile(obj);
        break;
    case 3:
        result = mp_profile_editor_handle_input(obj, &arg1);
        break;
    case 6:
        mp_profile_editor_save_and_close((PalMenuHandoffChild *)obj);
        break;
    case 7:
        result = mp_profile_editor_leave(obj);
        break;
    }
    slot = *(s32 *)(obj + 0x230);
    if (slot != -1) {
        entry = *(u8 **)(((u32)slot << 2) + obj + 0xB0);
        inner = *(u8 **)(entry + 0x58);
        mp_screen_set_hint(obj, (*(s32 (**)(u8 *))(inner + 0x44))(entry));
    } else {
        mp_screen_set_hint(obj, 0xFFFFFFFF);
    }
    return result;
}

typedef struct W W;
typedef struct EditorWidgetVtable {
    u8 pad0[0x74];
    void (*set_checked)(W *, s32);
    s32 (*is_checked)(W *);
    u8 pad7C[0xA4 - 0x7C];
    void (*set_selected)(W *, s32);
    s32 (*get_selected)(W *);
    u8 padAC[0xD0 - 0xAC];
    void (*fD0)(W *, s32);
    void (*set_value)(W *, s32);
    s32 (*get_value)(W *);
    u8 padDC[0xE8 - 0xDC];
    void (*set_text)(W *, char *);
    u8 padEC[0xF4 - 0xEC];
    char *(*get_text)(W *);
    u8 padF8[0x11C - 0xF8];
    s32 (*get_width)(W *, s32);
    f32 (*get_text_scale)(W *);
} EditorWidgetVtable;
struct W {
    u8 pad0[0x58];
    EditorWidgetVtable *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    W *xB0;
    W *xB4;
    W *xB8;
    W *xBC;
    W *xC0;
    W *xC4;
    W *xC8;
    W *xCC;
    W *xD0;
    W *xD4;
    W *xD8;
    W *xDC;
    W *xE0;
    u8 padE4[0x240 - 0xE4];
    s32 x240;
    u8 pad244[0x26C - 0x244];
    s32 x26C[5];
} Self;

typedef struct Team {
    u8 a;
    u8 b;
    u8 pad2[2];
    s32 c;
} Team;

typedef struct Entry {
    s32 x0;
    Team e[3];
    u8 x1C;
    char x1D[0x10];
    char x2D[0x10];
    u8 x3D;
    u8 x3E;
    u8 x3F;
    u8 x40;
    u8 pad41[0x160 - 0x41];
    u8 x160;
    u8 x161;
    s16 x162;
    u8 pad164[0x1E0 - 0x164];
} Entry;

s32 D_00221480[1] = {0};
extern char mp_profile_editor_name_ellipsis_reserve[];
extern char mp_profile_editor_name_ellipsis[];
extern s32 mp_skin_unlock_flags[];
extern s32 mp_unlockable_skin_ids[];

extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *);
extern s32 text_fit_length_pal(char *, f32, s32, char *);
extern void libc_strncpy(void *, void *, s32);
extern void libc_strcat(char *, char *);
extern void libc_strcpy(char *, char *);

#define CALL(o, f) (o)->vt->f(o)
#define CALL1(o, f, a) (o)->vt->f(o, a)

void mp_profile_editor_sync_fields(Self *self, s32 load) {
    Entry *e = (Entry *)&mp_profile_records[mp_edited_profile_index];
    char buf[0x50];
    W *w;
    s32 len;
    s32 v;
    s32 n;
    s32 i;

    if (load == 0) {
        libc_memset(buf, 0, 0x50);
        len = libc_strlen(e->x1D);
        w = self->xB0;
        v = w->vt->get_width(w, self->x240);
        w = self->xB0;
        n = text_fit_length_pal(e->x1D, w->vt->get_text_scale(w), (s32)(v * 0.6f), mp_profile_editor_name_ellipsis_reserve);
        libc_strncpy(buf, e->x1D, n);
        if (n < len) {
            libc_strcat(buf, mp_profile_editor_name_ellipsis);
        }
        w = self->xB0;
        w->vt->set_text(w, buf);
        for (i = 0; i < 5; i++) {
            if (e->x40 & mp_skin_unlock_flags[i]) {
                self->x26C[i] = -2;
                w = self->xD8;
                w->vt->fD0(w, mp_unlockable_skin_ids[i]);
            }
        }
        w = self->xB4;
        w->vt->set_selected(w, e->x1C);
        w = self->xB8;
        w->vt->set_selected(w, e->e[e->x1C].b);
        w = self->xBC;
        w->vt->set_selected(w, e->e[e->x1C].a);
        w = self->xC0;
        w->vt->set_value(w, e->e[e->x1C].c);
        w = self->xC4;
        w->vt->set_checked(w, e->x161 != 0);
        w = self->xC8;
        w->vt->set_checked(w, e->x40 & 1);
        w = self->xCC;
        w->vt->set_text(w, e->x2D);
        w = self->xD0;
        w->vt->set_selected(w, e->x3D);
        w = self->xD4;
        w->vt->set_checked(w, e->x3F == 0);
        w = self->xD8;
        w->vt->set_selected(w, e->x0);
        w = self->xDC;
        w->vt->set_value(w, e->x162);
        D_00221480[0] = e->x160;
        w = self->xE0;
        w->vt->set_selected(w, e->x3E);
    } else {
        w = self->xB4;
        e->x1C = w->vt->get_selected(w);
        w = self->xB8;
        e->e[e->x1C].b = w->vt->get_selected(w) != 0;
        w = self->xBC;
        e->e[e->x1C].a = w->vt->get_selected(w) != 0;
        w = self->xC0;
        e->e[e->x1C].c = w->vt->get_value(w);
        w = self->xC4;
        e->x161 = w->vt->is_checked(w);
        w = self->xC8;
        if (w->vt->is_checked(w) != 0) {
            e->x40 |= 1;
        } else {
            e->x40 &= ~1;
        }
        w = self->xCC;
        libc_strcpy(e->x2D, w->vt->get_text(w));
        w = self->xD0;
        e->x3D = w->vt->get_selected(w);
        w = self->xD4;
        e->x3F = w->vt->is_checked(w) ^ 1;
        w = self->xD8;
        e->x0 = w->vt->get_selected(w);
        w = self->xDC;
        e->x162 = w->vt->get_value(w);
        e->x160 = D_00221480[0];
        w = self->xE0;
        e->x3E = w->vt->get_selected(w);
    }
}
