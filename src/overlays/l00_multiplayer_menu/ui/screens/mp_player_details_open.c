#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad00[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x4];
    void (*set_label)(Widget *, s8 *);
    u8 pad2C[0x28];
    void (*f54)(Widget *, s32);
    u8 pad58[0x8C];
    void (*fE4)(Widget *);
} WidgetVtable;

struct Widget {
    u8 pad00[0x58];
    WidgetVtable *vtable;
};

typedef struct {
    u8 pad00[0xB0];
    Widget *fB0;
    Widget *unread_message_label;
    Widget *unread_message_icon;
    Widget *fBC;
    Widget *fC0[7];
    Widget *fDC;
    Widget *fE0;
    Widget *fE4;
    u8 padE8[0xC];
    Widget *fF4;
    Widget *fF8;
    Widget *fFC;
    Widget *f100;
    Widget *f104;
    Widget *f108;
    Widget *f10C;
    Widget *f110;
    Widget *f114;
    u8 pad118[0x26D - 0x118];
    u8 f26D;
    u8 f26E;
    u8 pad26F[0x27E - 0x26F];
    u8 f27E;
    u8 pad27F;
    s32 f280;
    u8 pad284[0x4];
    s32 f288;
    u8 f28C;
    u8 f28D;
    u8 f28E;
    u8 f28F;
} MpPlayerDetails;

typedef struct PalMultiplayerMenu PalMultiplayerMenu;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32 arg0);
extern void *mp_unread_message_icon_set(void *arg0);
extern void *mp_unread_message_label_set(void *arg0);
extern void mp_screen_start_widgets(PalMultiplayerMenu *menu);
extern void mp_screen_setup_frame(s32 arg0, s32 arg1, u32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 mp_clan_refresh(u8 *, s32);
extern u8 mp_message_deferred_dispatch_enabled;
extern s8 mp_message_prompt_dispatch_enabled;
extern s32 mp_player_details_pair_format[];
extern u8 *mp_player_details_percent_sign[];
extern s32 mp_session;

/* Set up the multiplayer menu widgets and their captions. */
void mp_player_details_open(MpPlayerDetails *menu)
{
    s8 text[0x50];
    Widget *item;
    s32 i;
    s32 on;

    mp_screen_setup_frame((s32)menu, 0x18, 0xFFFFFFFF);
    for (i = 0; i < 13; i++) {
        item = menu->fC0[i];
        item->vtable->f54(item, 0);
        item->vtable->set_state(item, 2, 0);
        item->vtable->fE4(item);
    }
    menu->fF4->vtable->set_state(menu->fF4, 3, 0);
    menu->fF8->vtable->set_state(menu->fF8, 3, 0);
    menu->fFC->vtable->set_state(menu->fFC, 3, 0);
    menu->f100->vtable->set_state(menu->f100, 0, 0);
    menu->f104->vtable->set_state(menu->f104, 3, 0);
    menu->f108->vtable->set_state(menu->f108, 0, 0);
    menu->f10C->vtable->set_state(menu->f10C, 0, 0);
    menu->f110->vtable->set_state(menu->f110, 0, 0);
    menu->f114->vtable->set_state(menu->f114, 0, 0);
    menu->fBC->vtable->set_state(menu->fBC, 1, 0);
    mp_screen_set_image(menu, 0x43, 1, 0x15, 0x14);
    mp_screen_set_image(menu, 0x44, 2, 3, 0xFFFFFFFF);
    menu->unread_message_label->vtable->set_state(menu->unread_message_label, 1, 0);
    menu->unread_message_icon->vtable->set_state(menu->unread_message_icon, 1, 0);
    libc_sprintf(text, (s8 *)mp_player_details_pair_format, func_L00_005C9F50(0x1334), func_L00_005C9F50(0x1335));
    menu->fDC->vtable->set_label(menu->fDC, text);
    libc_sprintf(text, (s8 *)mp_player_details_pair_format, func_L00_005C9F50(0x1336), func_L00_005C9F50(0x1337));
    menu->fE0->vtable->set_label(menu->fE0, text);
    libc_sprintf(text, (s8 *)mp_player_details_pair_format, func_L00_005C9F50(0x3646), mp_player_details_percent_sign);
    menu->fE4->vtable->set_label(menu->fE4, text);
    mp_screen_start_widgets((PalMultiplayerMenu *)menu);
    menu->f28E = 0;
    menu->f27E = 1;
    menu->f28F = 0;
    menu->f28D = 0;
    mp_clan_refresh(*(u8 **)(mp_session + 0x3C), 0);
    menu->f280 = -1;
    menu->f288 = -1;
    on = 1;
    mp_message_deferred_dispatch_enabled = on;
    mp_message_prompt_dispatch_enabled = on;
    mp_unread_message_icon_set(menu->unread_message_icon);
    mp_unread_message_label_set(menu->unread_message_label);
    menu->f28C = on;
    menu->f26E = on;
    menu->f26D = on;
}
