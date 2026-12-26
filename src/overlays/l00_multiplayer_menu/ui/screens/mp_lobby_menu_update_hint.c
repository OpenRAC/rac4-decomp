#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct { char pad[0x20]; void (*set_state)(Widget *, s32, s32); char pad2[0x20]; s32 (*get_hint)(Widget *); } WidgetVtbl;
struct Widget { char pad[0x58]; WidgetVtbl *vtable; };
typedef struct { char pad[0x10E]; u8 ready_states; } MatchSetup;
typedef struct {
    char pad[0xB0];
    Widget *widgets[53];
    Widget *f184;
    Widget *f188;
    char pad2[4];
    Widget *f190;
    char pad3[0x9C];
    s32 focused_item;
} LobbyScreen;
extern MatchSetup *match_setup;
extern void mp_screen_set_hint(void *, u32);

/* Selects a menu entry or resets three widgets when the session is past state 6. */
void mp_lobby_menu_update_hint(LobbyScreen *arg0) {
    Widget *o;
    s32 i;

    if (match_setup != NULL && match_setup->ready_states >= 7) {
        o = arg0->f184;
        o->vtable->set_state(o, 1, 0);
        o = arg0->f188;
        o->vtable->set_state(o, 1, 0);
        o = arg0->f190;
        o->vtable->set_state(o, 1, 0);
        mp_screen_set_hint(arg0, -1);
        return;
    }
    i = arg0->focused_item;
    if (i != -1) {
        o = arg0->widgets[i];
        mp_screen_set_hint(arg0, o->vtable->get_hint(o));
        return;
    }
    mp_screen_set_hint(arg0, -1);
}
