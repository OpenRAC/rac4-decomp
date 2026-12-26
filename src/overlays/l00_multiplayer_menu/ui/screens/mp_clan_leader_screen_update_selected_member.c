/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_clan_leader_screen_update_selected_member.c at 85133d8c51d323f619893ba19fe17d02fe3edb9a. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_player_lookup_account_info(u8 *st, s32 arg1);
extern u8 *mp_player_lookup_find_by_id(u8 *arg0, s32 arg1);
extern u8 *mp_session;

typedef struct MpWidget MpWidget;

typedef struct {
    u8 pad00[0xA8];
    s32 (*get_cursor)(MpWidget *);
} MpWidgetVtable;

struct MpWidget {
    u8 pad00[0x58];
    MpWidgetVtable *vtable;
};

typedef struct {
    u8 pad00[0xBC];
    MpWidget *member_list;
    u8 padC0[0x170];
    s32 selected_widget;
    u8 pad234[0x38];
    s32 member_ids[0x82];
    s32 shown_member_id;
    s32 selected_member_id;
} MpClanLeaderScreen;

/* Refresh the pending menu selection in state 3 and apply nonnegative changes when the profile flag is clear.
   The do/while (0) wrap weights the menu global's references so it takes $s0, as retail
   (docs/agents/levers.md); plain wordings give 30/204 with $s0/$s1 swapped. */
void mp_clan_leader_screen_update_selected_member(MpClanLeaderScreen *arg0) {
    u8 *base = mp_session;
    u8 *st = *(u8 **)(base + 0x5C);

    if (arg0->selected_widget == 3) {
        u8 *p3C;
        MpWidget *obj = arg0->member_list;
        if (obj->vtable->get_cursor(obj) >= 0) {
            obj = arg0->member_list;
            arg0->selected_member_id = arg0->member_ids[obj->vtable->get_cursor(obj)];
        }
        do {
            do {
                do {
                    do {
                        p3C = *(u8 **)(base + 0x3C);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        if (p3C[0x3D8] != 0) {
            return;
        }
    } else {
        u8 *p3C = *(u8 **)(base + 0x3C);
        if (p3C[0x3D8] != 0) {
            return;
        }
    }

    {
        s32 selection = arg0->selected_member_id;
        if (selection >= 0 && selection != arg0->shown_member_id) {
            mp_player_lookup_find_by_id(st, selection);
            mp_player_lookup_account_info(st, arg0->selected_member_id);
            arg0->shown_member_id = arg0->selected_member_id;
        }
    }
}
