#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VTable {
    u8 _p0[0x18];
    s32 (*f18)(void *, s32);
    u8 _p1C[0xCC];
    void (*fE8)(void *, void *);
    u8 _pEC[0x8];
    void *(*fF4)(void *);
} VTable;

typedef struct Item {
    u8 _p0[0x58];
    VTable *vt;
    u8 _p5C[0x228];
    u8 x284[0xD8];
    u8 x35C;
} Item;

typedef struct Self {
    u8 _p0[0xB4];
    Item *xB4;
    u8 _pB8[0x178];
    s32 x230;
    u8 _p234[0x34];
    Item *x268;
    u8 _p26C[0x10];
    s32 x27C;
    u8 _p280[4];
    u8 x284;
    u8 _p285[3];
    void *x288;
    u8 x28C[0xD4];
    u8 x360;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

extern Ctx *mp_menu_manager;
extern s32 memcard_card_type[];

extern char *libc_strcpy(void *, void *);
extern void mp_text_entry_refresh_shown_text(Self *);
extern s32 mp_screen_input_selected_widget(Self *, s32);
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);

/* Updates the text entry screen and handles its input: copies the keyboard's text into the
   destination on accept, sets the result (1 accept, 2 cancel, 4 connection lost) and requests
   page 0x2A to go back. Returns 1 when the input was used. */
s32 mp_text_entry_screen_update(Self *self, s32 msg)
{
    s32 r;
    s32 m;
    Item *it;
    u8 *p;

    if (self->x284 != 0) {
        mp_text_entry_refresh_shown_text(self);
        self->x284 = 0;
    }
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (self->x230 == 2) {
        it = self->x268;
        r = it->vt->f18(it, msg);
        if (self->x268->x35C != 0 || (r != 0 && msg != 1 && msg != 2 && msg != 3 && msg != 4)) {
            p = self->x28C;
            libc_strcpy(p, self->x268->x284);
            self->xB4->vt->fE8(self->xB4, p);
            mp_text_entry_refresh_shown_text(self);
        }
        if (r != 0) {
            return 1;
        }
    }
    if (mp_screen_input_selected_widget(self, msg) != 0) {
        return 1;
    }
    if (self->x360 != 0 && memcard_card_type[0] != 2) {
        *(s32 *)((u8 *)self + 0x27C) = 4;
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if ((msg == 7 && self->x230 == 3) || msg == 5) {
        *(s32 *)((u8 *)self + 0x27C) = 2;
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if ((u32)(msg - 6) < 2) {
        self->x27C = 1;
        libc_strcpy(self->x288, self->xB4->vt->fF4(self->xB4));
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    return 0;
}
