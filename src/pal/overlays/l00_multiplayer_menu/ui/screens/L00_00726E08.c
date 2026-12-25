#include "common.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x44];
    s32 (*x44)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA8 - 0x98];
    s32 (*xA8)(VObj *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*xB4)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[3];
    VObj *xBC;
    u8 padC0[0x230 - 0xC0];
    s32 focus_slot;
    u8 pad234[0x240 - 0x234];
    s32 widget_id_base;
    u8 pad244[0x264 - 0x244];
    u8 refresh_pending;
    u8 pad265[0x26C - 0x265];
    char new_name[0x10];
    s32 x27C;
    s32 invite_ids[64];
} Menu;

typedef struct {
    u8 pad0[0x14];
    s32 x14;
    u8 pad18[0x3C - 0x18];
    u8 *x3C;
    u8 pad40[0x68 - 0x40];
    u8 *x68;
} Glob;

typedef struct {
    u8 pad0[0x100];
    void *x100;
} Ctx;

extern Glob *D_002234A4;
extern Ctx *mp_menu_manager;
extern char D_00220F48[];

extern void func_L00_00726D70(u8 *);
extern s32 func_L00_00727320(Menu *);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_007273B0(Menu *);
extern s32 func_L00_0071B550(void *, s32);
extern s32 func_L00_007697C0(s32);
extern s32 func_L00_0071AC10(void *);
extern void func_L00_0071EA40(void *, s32);
extern const char *func_0045E850(s32);
extern u32 libc_strlen(const char *);
extern s32 mp_news_check_text(u8 *, u8 *, s32);
extern s32 func_L00_0076CEB0(u8 *, char *);
extern s32 func_L00_0076CA60(u8 *, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_L00_0076E450(u8 *, s32, s32, char *);
extern void func_L00_0071F8B0(void *, u32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);

/* Handles the screen for a player without a clan: one button asks for a name and creates a clan,
   and the two buttons on a selected invitation confirm and accept or decline it (response 1 or
   2, probably in that order). Returns 1 when the input is consumed. */
s32 func_L00_00726E08(Menu *screen, s32 input) {
    char text[0x50];
    u8 *request_object;
    u8 *clan;
    s32 id;
    s32 r;

    func_L00_00726D70((u8 *)screen);
    clan = D_002234A4->x3C;
    request_object = D_002234A4->x68;
    if (func_L00_00727320(screen)) {
        return 1;
    }
    {
        s32 a = screen->xBC->x58->x90(screen->xBC);
        s32 b = screen->xBC->x58->x8C(screen->xBC);
        s32 c = screen->xBC->x58->x94(screen->xBC);

        func_L00_00769968(a, b, c, screen->widget_id_base | 0xA, screen->widget_id_base | 0xB, screen->widget_id_base | 9, screen->widget_id_base | 8, screen->widget_id_base | 6);
    }
    func_L00_007273B0(screen);
    if (func_L00_0071B550(screen, input)) {
        return 1;
    }
    if (input == 6) {
        void *field;
        s32 saved;
        s32 result;

        func_L00_007697C0(0x9E);
        screen->new_name[0] = 0;
        field = mp_menu_manager->x100;
        saved = func_L00_0071AC10(field);
        {
            Ctx *context = mp_menu_manager;
            result = func_L00_0071D9E8((struct Context *)context, func_0045E850(0x3113), screen->new_name, 0, 0x10, 1, 0, 0, 0);
        }
        func_L00_0071EA40(field, saved);
        if (result != 2 && libc_strlen(screen->new_name) != 0) {
            func_L00_007697C0(0xA0);
            if (mp_news_check_text(request_object, (u8 *)screen->new_name, 0)) {
                if (!func_L00_0076CEB0(clan, screen->new_name)) {
                    Glob *g = D_002234A4;
                    s32 err = g->x14;

                    g->x14 = 0;
                    if (err == 0x18) {
                        Ctx *context = mp_menu_manager;
                        char *title = D_00220F48;

                        mp_menu_show_message_box(context, (s32)title, (s32)func_0045E850(0x12DE), 4, 0, 0, 0, 0.6f);
                    } else {
                        Ctx *context = mp_menu_manager;
                        char *title = D_00220F48;

                        mp_menu_show_message_box(context, (s32)title, (s32)func_0045E850(0x12DB), 4, 0, 0, 0, 0.6f);
                    }
                }
                func_L00_0076CA60(clan, 0);
            } else {
                Ctx *context = mp_menu_manager;
                const char *label = func_0045E850(0x3114);

                mp_menu_show_message_box(context, (s32)label, (s32)func_0045E850(0x3115), 4, 0, 0, 0, 0.6f);
            }
        } else {
            func_L00_007697C0(0x9F);
        }
        return 1;
    }
    if (input == 7) {
        if (screen->focus_slot == 3) {
            r = screen->xBC->x58->xA8(screen->xBC);
            if (r >= 0 && (id = screen->invite_ids[r]) >= 0) {
                const char *fmt = func_0045E850(0x149E);
                Ctx *context;

                libc_sprintf(text, fmt, screen->xBC->x58->xB4(screen->xBC));
                context = mp_menu_manager;
                if (mp_menu_show_message_box(context, (s32)func_0045E850(0x1031), (s32)text, 3, 0, 0, 0, 0.6f) == 1) {
                    func_L00_0076E450(clan, id, 1, D_00220F48);
                }
                func_L00_0076CA60(D_002234A4->x3C, 0);
                screen->refresh_pending = 1;
            }
            return 1;
        }
    } else if (input == 8) {
        if (screen->focus_slot == 3) {
            r = screen->xBC->x58->xA8(screen->xBC);
            if (r >= 0 && (id = screen->invite_ids[r]) >= 0) {
                const char *fmt = func_0045E850(0x1039);
                Ctx *context;
                s32 result;

                libc_sprintf(text, fmt, screen->xBC->x58->xB4(screen->xBC));
                context = mp_menu_manager;
                result = mp_menu_show_message_box(context, (s32)func_0045E850(0x1031), (s32)text, 3, 0, 0, 0, 0.6f);
                if (result == 1) {
                    func_L00_0076E450(D_002234A4->x3C, id, 2, D_00220F48);
                    screen->refresh_pending = result;
                }
            }
            return 1;
        }
    }
    if (screen->focus_slot != -1) {
        func_L00_0071F8B0(screen, screen->xB0[screen->focus_slot]->x58->x44(screen->xB0[screen->focus_slot]));
    } else {
        func_L00_0071F8B0(screen, 0xFFFFFFFF);
    }
    return 0;
}
