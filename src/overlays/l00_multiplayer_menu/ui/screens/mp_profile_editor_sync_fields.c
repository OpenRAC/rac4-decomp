#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
} SubEntry8;

typedef struct {
    s32 f0;
    SubEntry8 f4[3];
    u8 f1C;
    char name[0x10];
    char password[0x10];
    u8 f3D;
    u8 pad3E;
    u8 f3F;
    u8 flags;
    u8 pad41[0x11F];
    u8 f160;
    u8 f161;
    s16 f162;
    u8 pad164[0x7C];
} MpProfile;

typedef struct {
    u8 pad0[0x74];
    void (*set_checked)(void *, s32);
    s32 (*is_checked)(void *);
    u8 pad7C[0x28];
    void (*set_selected)(void *, s32);
    s32 (*get_selected)(void *);
    u8 padAC[0x24];
    void (*fD0)(void *, s32);
    void (*set_value)(void *, s32);
    s32 (*get_value)(void *);
    u8 padDC[0xC];
    void (*set_text)(void *, char *);
    u8 padEC[0x8];
    char *(*get_text)(void *);
    u8 padF8[0x24];
    s32 (*get_width)(void *, s32);
    f32 (*get_text_scale)(void *);
} EditorWidgetVtable;

typedef struct {
    u8 pad0[0x58];
    EditorWidgetVtable *vtbl;
} Widget;

typedef struct {
    u8 pad0[0xB0];
    Widget *name_widget;
    Widget *fB4;
    Widget *fB8;
    Widget *fBC;
    Widget *fC0;
    Widget *fC4;
    Widget *fC8;
    Widget *password_widget;
    Widget *fD0;
    Widget *fD4;
    Widget *fD8;
    Widget *fDC;
    u8 padE0[0x160];
    s32 gui_id_base;
    u8 pad244[0x28];
    s32 f26C[5];
} ProfileEditorWidgets;

s32 mp_edited_profile_index __attribute__((weak)) = 0;
s32 D_002213C0 __attribute__((weak)) = 0;
extern MpProfile mp_profile_records[];
extern char mp_profile_editor_name_ellipsis_reserve[];
extern char mp_profile_editor_name_ellipsis[];
extern u32 mp_skin_unlock_flags[];
extern s32 mp_unlockable_skin_ids[];

extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern char *libc_strcat(char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern s32 text_fit_length(const char *, s32, const char *, f32);

/* Moves the edited profile's settings between the record and the editor widgets: with save zero
   the record is loaded into the widgets (a long name is cut short with a suffix), otherwise the
   widget values are written back. */
void mp_profile_editor_sync_fields(ProfileEditorWidgets *screen, s32 save) {
    MpProfile *profile = &mp_profile_records[mp_edited_profile_index];

    if (save == 0) {
        char buf[0x50];
        s32 len;
        s32 w;
        f32 scale;
        s32 fit;
        s32 i;

        libc_memset(buf, 0, 0x50);
        len = libc_strlen(profile->name);
        w = screen->name_widget->vtbl->get_width(screen->name_widget, screen->gui_id_base);
        scale = screen->name_widget->vtbl->get_text_scale(screen->name_widget);
        fit = text_fit_length(profile->name, (s32)((f32)w * 0.6f), mp_profile_editor_name_ellipsis_reserve, scale);
        libc_strncpy(buf, profile->name, fit);
        if (fit < len) {
            libc_strcat(buf, mp_profile_editor_name_ellipsis);
        }
        screen->name_widget->vtbl->set_text(screen->name_widget, buf);

        for (i = 0; i < 5; i++) {
            if (profile->flags & mp_skin_unlock_flags[i]) {
                screen->f26C[i] = -2;
                screen->fD8->vtbl->fD0(screen->fD8, mp_unlockable_skin_ids[i]);
            }
        }

        screen->fB4->vtbl->set_selected(screen->fB4, profile->f1C);
        screen->fB8->vtbl->set_selected(screen->fB8, profile->f4[profile->f1C].f1);
        screen->fBC->vtbl->set_selected(screen->fBC, profile->f4[profile->f1C].f0);
        screen->fC0->vtbl->set_value(screen->fC0, profile->f4[profile->f1C].f4);
        screen->fC4->vtbl->set_checked(screen->fC4, profile->f161 != 0);
        screen->fC8->vtbl->set_checked(screen->fC8, profile->flags & 1);
        screen->password_widget->vtbl->set_text(screen->password_widget, profile->password);
        screen->fD0->vtbl->set_selected(screen->fD0, profile->f3D);
        screen->fD4->vtbl->set_checked(screen->fD4, profile->f3F == 0);
        screen->fD8->vtbl->set_selected(screen->fD8, profile->f0);
        screen->fDC->vtbl->set_value(screen->fDC, profile->f162);
        D_002213C0 = profile->f160;
    } else {
        profile->f1C = screen->fB4->vtbl->get_selected(screen->fB4);
        profile->f4[profile->f1C].f1 = screen->fB8->vtbl->get_selected(screen->fB8) != 0;
        profile->f4[profile->f1C].f0 = screen->fBC->vtbl->get_selected(screen->fBC) != 0;
        profile->f4[profile->f1C].f4 = screen->fC0->vtbl->get_value(screen->fC0);
        profile->f161 = screen->fC4->vtbl->is_checked(screen->fC4);
        if (screen->fC8->vtbl->is_checked(screen->fC8) != 0) {
            profile->flags |= 1;
        } else {
            profile->flags &= ~1;
        }
        libc_strcpy(profile->password, screen->password_widget->vtbl->get_text(screen->password_widget));
        profile->f3D = screen->fD0->vtbl->get_selected(screen->fD0);
        profile->f3F = screen->fD4->vtbl->is_checked(screen->fD4) ^ 1;
        profile->f0 = screen->fD8->vtbl->get_selected(screen->fD8);
        profile->f162 = screen->fDC->vtbl->get_value(screen->fDC);
        profile->f160 = D_002213C0;
    }
}
