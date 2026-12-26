#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct EditorWidget EditorWidget;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(EditorWidget *, s32, s32);
    u8 pad24[0x78 - 0x24];
    s32 (*is_checked)(EditorWidget *);
    u8 pad7C[0xA8 - 0x7C];
    s32 (*get_selected)(EditorWidget *);
    u8 padAC[0xE8 - 0xAC];
    void (*set_text)(EditorWidget *, s32);
} EditorWidgetVtable;
struct EditorWidget {
    u8 pad0[0x58];
    EditorWidgetVtable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    EditorWidget *xB0;
    u8 padB4[0xC8 - 0xB4];
    EditorWidget *xC8;
    EditorWidget *xCC;
    u8 padD0[0xD8 - 0xD0];
    EditorWidget *xD8;
    u8 padDC[0xE8 - 0xDC];
    EditorWidget *xE8;
    u8 padEC[0xF0 - 0xEC];
    EditorWidget *xF0;
    u8 padF4[0x260 - 0xF4];
    s32 x260;
} ProfileEditorScreen;

typedef struct {
    u8 pad0[0x162];
    s16 x162;
    u8 pad164[0x1E0 - 0x164];
} MpProfile;

s32 mp_edited_profile_index = 0;
s32 mp_preview_skin = -1;
extern s32 D_00171D44[];
extern s32 memcard_card_type[];
extern MpProfile mp_profile_records[];
extern MpProfile mp_profiles[];
extern char mp_profile_editor_label_format[];

extern s32 libc_memcmp(void *, void *, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 text_get(s32);
extern void mp_preview_model_set_class(s32, s32);
extern void mp_profile_editor_sync_fields(ProfileEditorScreen *, s32);

#define PR(k) { char *f = D_002215A0; func_0011D920(buf, f, func_0045E038(k)); p->x260 = 1; }

/* Fills in a menu page again: passes a changed choice on, and shows whether the edited entry differs from the saved one. */
void mp_profile_editor_refresh(ProfileEditorScreen *p) {
    char buf[32];
    s32 old_skin;
    s32 skin;
    s32 s;
    MpProfile *profile;

    old_skin = mp_preview_skin;
    skin = p->xD8->x58->get_selected(p->xD8);
    mp_preview_skin = skin;
    if (old_skin != skin) {
        mp_preview_model_set_class(skin, 0);
    }
    mp_profile_editor_sync_fields(p, 1);
    profile = &mp_profile_records[mp_edited_profile_index];
    D_00171D44[0] = profile->x162;
    if (libc_memcmp(profile, &mp_profiles[mp_edited_profile_index], 0x1E0) != 0) {
        PR(0x1256);
    } else {
        PR(0x100);
    }
    s = text_get(0x1CAB);
    if (memcard_card_type[0] != 2) {
        p->xE8->x58->set_text(p->xE8, s);
        p->xE8->x58->set_state(p->xE8, 3, 0);
    } else {
        p->xE8->x58->set_text(p->xE8, s);
        p->xE8->x58->set_state(p->xE8, 2, 0);
    }
    p->xF0->x58->set_text(p->xF0, text_get(0x100));
    p->xB0->x58->set_state(p->xB0, 4, 0);
    if (p->xC8->x58->is_checked(p->xC8) != 0) {
        p->xCC->x58->set_state(p->xCC, 4, 0);
    } else {
        p->xCC->x58->set_state(p->xCC, 3, 0);
    }
}
