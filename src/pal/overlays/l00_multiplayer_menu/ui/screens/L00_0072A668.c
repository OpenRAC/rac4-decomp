#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x20];
    u32 (*hint)(PalMenuItem *);
    u8 pad48[0x44];
    s32 (*get8C)(PalMenuItem *);
    s32 (*get90)(PalMenuItem *);
    s32 (*get94)(PalMenuItem *);
    u8 pad98[0x10];
    s32 (*selected)(PalMenuItem *);
    u8 padAC[8];
    const char *(*name)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x268 - 0x244];
    s32 count;
    s32 ids[64];
    u8 pad36C[8];
    s32 choices[64];
} Menu;

typedef struct {
    u8 pad00[0x5C];
    u8 *service;
} Session;

typedef struct {
    u8 pad00[0x18];
    s32 id;
} Entry;

extern char D_00220F88[];
extern void func_L00_0072ACF0(Menu *);
extern void func_L00_0072AFB0(Menu *);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0072AC80(void *);
extern s32 func_L00_0072AA68(Menu *, s32);
extern s32 func_L00_0071B550(PalMultiplayerMenu *, s32);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_007274E0(u8 *, s32);
extern s32 func_L00_007697C0(s32);
extern u32 libc_strlen(const char *);
extern u8 *func_L00_0077C0E0(u8 *, char *);
extern s32 func_L00_0072B3F8(Menu *, s32);
extern void func_L00_0071F8B0(void *, u32);

static inline void refresh(Menu *s, s32 row, s32 first)
{
    s32 a = ((Methods *)s->menu.fB0[row]->f58)->get90(s->menu.fB0[row]);
    s32 b = ((Methods *)s->menu.fB0[row]->f58)->get8C(s->menu.fB0[row]);
    s32 c = ((Methods *)s->menu.fB0[row]->f58)->get94(s->menu.fB0[row]);
    s32 t = s->menu.f240;
    func_L00_00769968(a, b, c, t | (first + 4), t | (first + 5), t | (first + 3), t | (first + 2), t | first);
}

static inline u32 lookup(u8 *service, char *name, s32 *id)
{
    Entry *entry = (Entry *)func_L00_0077C0E0(service, name);
    u32 valid;
    if (entry) *id = entry->id;
    valid = 0;
    if (entry) valid = (u32)~entry->id >> 31;
    return valid;
}

/* Handles the invitation screen: in the sent list a confirmed entry is canceled, and in the
   player list the chosen player is invited, where the first row asks for a name to search.
   Returns 1 when the input is consumed. */
s32 func_L00_0072A668(Menu *s, s32 input)
{
    u8 *service = ((Session *)D_002234A4)->service;
    s32 index, id;

    func_L00_0072ACF0(s);
    func_L00_0072AFB0(s);
    refresh(s, 5, 6);
    refresh(s, 4, 0x17);
    if (func_L00_0072AC80(s)) return 1;
    if (func_L00_0072AA68(s, input)) return 1;
    if (func_L00_0071B550(&s->menu, input)) goto consumed;
    if (input == 7) {
        switch (s->menu.f230) {
        case 4: {
            char question[256];
            const char *format;
            index = ((Methods *)s->menu.fB0[4]->f58)->selected(s->menu.fB0[4]);
            if (index >= 0) {
                id = s->ids[index];
                if (id < 0) return 1;
                format = func_0045E850(0x1B76);
                libc_sprintf(question, format, ((Methods *)s->menu.fB0[4]->f58)->name(s->menu.fB0[4]));
                if (mp_menu_show_message_box(mp_menu_manager, (s32)question, (s32)D_00220F88, 3, 0, 0, 0, 0.6f) == 1)
                    func_L00_007274E0((u8 *)s, id);
            }
            return 1;
        }
        case 5:
            func_L00_007697C0(0xAD);
            index = ((Methods *)s->menu.fB0[5]->f58)->selected(s->menu.fB0[5]);
            if (index < 0) return 1;
            if (index == 0) {
                char name[16];
                char message[240];
                struct Context *menu = mp_menu_manager;
                name[0] = 0;
                if (func_L00_0071D9E8(menu, D_00220F88, name, 0, 15, 0, 0, NULL, 1) == 2) return 1;
                if (libc_strlen(name)) {
                    s32 found;
                    if ((u8)lookup(service, name, &found)) {
                        func_L00_0072B3F8(s, found);
                    } else {
                        struct Context *ctx;
                        libc_sprintf(message, func_0045E850(0x1175), name);
                        ctx = mp_menu_manager;
                        mp_menu_show_message_box(ctx, (s32)func_0045E850(0xFDE), (s32)message, 4, 0, 0, 0, 0.6f);
                    }
                }
            } else {
                s32 id = s->choices[index];
                if (id >= 0) func_L00_0072B3F8(s, id);
            }
consumed:
            return 1;
        }
    }
    if (s->menu.f230 != -1) {
        PalMenuItem *item = s->menu.fB0[s->menu.f230];
        func_L00_0071F8B0(s, ((Methods *)item->f58)->hint(item));
    } else {
        func_L00_0071F8B0(s, 0xFFFFFFFF);
    }
    return 0;
}
