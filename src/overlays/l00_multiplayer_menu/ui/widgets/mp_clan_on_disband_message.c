#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Ent Ent;
typedef struct EntVt EntVt;
struct EntVt {
    char _p0[0x144];
    s32 (*get_screen_kind)(Ent *, EntVt *);
};
struct Ent {
    char _p0[0x58];
    EntVt *vtable;
};

extern s32 func_L00_005C9F50(s32);
extern s32 mp_menu_show_message_box(u8 *owner, u8 *menu, s32 text, s32 a3, s32 t0, s32 t1, s32 t2, f32 f);
extern u8 D_00220A78[];
extern u8 *mp_menu_manager;

/* For event 2 with no confirmation panel open, shows message 0x1732, sets a flag on the current
   screen according to its kind (5, 6 or 10) and returns 2; otherwise returns 1. */
s32 mp_clan_on_disband_message(s32 event) {
    s32 result;
    u8 *owner;
    u8 *e;
    u8 *o;
    Ent *screen;
    s32 kind;

    result = 1;
    owner = mp_menu_manager;
    if (event == 2) {
        o = *(u8 **)(owner + 0x108);
        e = NULL;
        if (o != NULL) {
            e = (*(u8 *)(o + 0xA8) ^ 1) ? NULL : o;
        }
        if (e == NULL) {
            result = 2;
            mp_menu_show_message_box(owner, D_00220A78, func_L00_005C9F50(0x1732), 4, 0, 0, 0, 0.6f);
            screen = *(Ent **)(mp_menu_manager + 0x108);
            kind = screen->vtable->get_screen_kind(screen, screen->vtable);
            if (kind == 5) {
                *((u8 *)screen + 0x390) = 1;
            } else if (kind == 6) {
                *((u8 *)screen + 0x274) = 1;
            } else if (kind == 10) {
                *((u8 *)screen + 0x2882) = 1;
            }
        }
    }
    return result;
}
