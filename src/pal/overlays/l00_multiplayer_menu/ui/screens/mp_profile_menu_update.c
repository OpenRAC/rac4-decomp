#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Item Item;

typedef struct {
    u8 pad00[0x20];
    s32 (*show)(Item *, s32, s32);
    u8 pad24[0x20];
    u32 (*hint)(Item *);
    u8 pad48[0xA0];
    void (*description)(Item *, const char *);
} Methods;

struct Item {
    u8 pad00[0x58];
    Methods *methods;
};

typedef struct {
    u8 pad00[0x30];
    s32 state;
    u8 pad34[4];
} Request;

typedef struct {
    u8 pad00[0xB0];
    Item *items[(0x230 - 0xB0) / 4];
    s32 row;
    u8 pad234[0x30];
    u8 leaving;
    u8 pad265[3];
    Request request;
    u8 result[0x40];
    u8 online;
    u8 pad2E1[3];
    s32 count;
    u8 told;
} Screen;

typedef struct {
    u8 pad00[0x9C];
    void *timer;
    u8 padA0[0x74];
    u8 busy;
    u8 pad115[3];
    s32 next;
} Context;

typedef struct {
    u8 pad00[0x34];
    s32 *profile;
    u8 pad38[0x2C];
    u8 *link;
} Session;

typedef struct {
    u8 pad00[8];
    s32 f8;
    u8 pad0C[8];
    s32 f14;
    u8 pad18[0x1AC];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} MemcardState;

typedef struct {
    u8 pad00[0x25C];
    s32 f25C;
    u8 pad260[0x74];
    u8 f2D4;
} Server;

typedef struct {
    s32 pad00;
    struct {
        u8 f0;
        u8 f1;
        s32 f4;
    } parts[3];
    u8 f1C;
    u8 pad1D[0xBF];
    u8 used;
    u8 padDD[0x84];
    u8 f161;
    u8 pad162[0x7E];
} Slot;

typedef struct {
    s32 value;
    u8 pad04[0x1C];
} Setting;

typedef struct {
    Setting second[3];
    Setting first[3];
    Setting value[3];
    u8 f120;
    u8 pad121[7];
    u8 f128;
} PlayerOptionSlots;

extern Context *mp_menu_manager;
extern Session *mp_session_pal;
extern MemcardState memcard_state_pal;
extern Server online_session_state_pal;
extern Slot mp_profiles[];
extern PlayerOptionSlots player_option_slots;
extern const char mp_profile_menu_empty_text[];

u8 mp_profile_menu_online_shown = 0;

extern const char *text_get(s32);
extern const char *message_text_get(s32);
extern void ez_net_ctl_get_status(Request *, void *, s32);
extern void mp_session_close_current(void);
extern void mp_account_sign_out(void);
extern void mp_message_lists_reset(void);
extern void func_L00_0070E3E0(void);
extern void mp_lobby_state_clear(void);
extern s32 mp_menu_show_message_box_pal(void *, const char *, const char *, s32, s32, s32, s32, f32);
extern void mp_screen_set_hint(Screen *, u32);
extern void mp_profile_editor_set_profile(s32, s32);
extern void mp_net_timer_start(void *);
extern s32 mp_net_timer_elapsed(void *);
extern void mp_profile_menu_fetch_online_profile(Screen *, s32, s32);
extern void mp_profile_menu_show_profiles(Screen *);
extern void mp_profile_menu_load_profile(Screen *, s32, s32);
extern s32 func_L00_0075A970(Screen *, s32 *);
extern void mp_menu_play_sound(s32);
extern void mp_account_logout_checked(s32 *);
extern void mp_lobby_reset_pal(Session *);
extern s32 mp_lobby_start(Session *);
extern s32 mp_lobby_stop(Session *);


/* Set the busy flag and return what it was. */
static inline u8 set_busy(Context *ctx, u8 busy)
{
    u8 old = ctx->busy;

    ctx->busy = busy;
    return old;
}

static inline void show(Item *item, s32 state)
{
    item->methods->show(item, state, 0);
}

/* Handles input on the profile list: opens the online session, passes the input to the chosen
   profile or the new-profile row, and asks for confirmation before going back. Returns 1 when
   the input was used; a profile id of -1 means no profile. */
s32 mp_profile_menu_update(Screen *page, s32 *input)
{
    Context *ctx;
    s32 handled, slot, key;

    if (page->leaving && (u32)(*input - 5) < 4) return 1;
    if (!page->told && !memcard_state_pal.f14) {
        Context *menus = mp_menu_manager;

        mp_menu_show_message_box_pal(menus, mp_profile_menu_empty_text, message_text_get(0x196), 4, 0, 0, 0, 0.6f);
        page->told = 1;
        return 1;
    }
    ctx = mp_menu_manager;
    handled = 0;
    slot = page->row - 2;
    if (memcard_state_pal.f1C4 >= 3) {
        handled = 1;
    } else if (memcard_state_pal.f1CC >= 0) {
        handled = 1;
    } else if (func_L00_0075A970(page, input)) {
        handled = 1;
    } else {
        mp_profile_menu_show_profiles(page);
        if (!mp_profile_menu_online_shown && page->online) {
            s32 *profile = mp_session_pal->profile;
            u8 *link = mp_session_pal->link;

            if (page->row == -1) page->row = 2;
            mp_screen_set_hint(page, page->items[page->row]->methods->hint(page->items[page->row]));
            mp_profile_menu_online_shown = 1;
            show(page->items[9], 1);
            show(page->items[11], 1);
            show(page->items[10], 1);
            if (~*profile) {
                page->items[8]->methods->description(page->items[8], text_get(0xF79));
                if (link[0x11E]) mp_account_sign_out();
                else mp_account_logout_checked(profile);
            }
            if (link[0x11E]) {
                page->items[8]->methods->description(page->items[8], text_get(0xF79));
                mp_session_close_current();
            }
            if (online_session_state_pal.f2D4) mp_lobby_stop(mp_session_pal);
            if (!online_session_state_pal.f2D4) {
                mp_lobby_start(mp_session_pal);
                mp_menu_play_sound(0x6A);
            }
            page->items[8]->methods->description(page->items[8], text_get(0x23C6));
            show(page->items[9], 2);
            show(page->items[11], 2);
            show(page->items[10], 2);
        }
        if (slot == page->count) {
            if (*input == 7) {
                mp_menu_play_sound(0x1C);
                handled = 1;
                mp_profile_editor_set_profile(slot, 1);
                ctx->next = 0x1E;
            }
        } else if (slot >= 0 && slot < page->count && mp_profiles[slot].used) {
            if (*input == 7 && !online_session_state_pal.f25C && page->online) {
                s32 i;

                mp_menu_play_sound(0x69);
                for (i = 0; i < 3; i++) {
                    player_option_slots.second[i].value = mp_profiles[slot].parts[i].f1 ^ 1;
                    player_option_slots.first[i].value = mp_profiles[slot].parts[i].f0 ^ 1;
                    player_option_slots.value[i].value = mp_profiles[slot].parts[i].f4;
                }
                player_option_slots.f120 = mp_profiles[slot].f1C;
                player_option_slots.f128 = mp_profiles[slot].f161;
                mp_profile_menu_load_profile(page, slot, 0);
                handled = 1;
            } else if (*input == 6) {
                mp_menu_play_sound(0x1C);
                handled = 1;
                mp_profile_editor_set_profile(slot, 0);
                ctx->next = 0x1E;
            } else if (*input == 8) {
                if (memcard_state_pal.f8 == 2) {
                    mp_profile_menu_fetch_online_profile(page, slot, 0);
                    handled = 1;
                }
            }
        }
        key = *input;
        if (key == 5 && !page->online) {
            mp_menu_play_sound(0x1A);
            handled = 1;
            mp_menu_manager->next = 0x1A;
        } else if (!handled && key == 5 && !page->leaving) {
            if (!online_session_state_pal.f25C) {
                const char *title = text_get(0xF5F);

                handled = mp_menu_show_message_box_pal(ctx, title, text_get(0x1031), 3, 0, 0, 0, 0.6f);
                if (handled == 1) {
                    u8 busy = set_busy(ctx, 1);

                    show(page->items[9], 1);
                    show(page->items[11], 1);
                    show(page->items[10], 1);
                    if (~*mp_session_pal->profile) {
                        page->items[8]->methods->description(page->items[8], text_get(0xF79));
                        mp_account_sign_out();
                    }
                    if (mp_session_pal->link[0x11E]) mp_session_close_current();
                    page->items[8]->methods->description(page->items[8], text_get(0xF6D));
                    if (online_session_state_pal.f2D4) mp_lobby_stop(mp_session_pal);
                    ctx->busy = busy;
                    ez_net_ctl_get_status(&page->request, page->result, 0x40);
                    if (page->request.state != 5 && page->request.state != 0) {
                        page->leaving = 1;
                        mp_net_timer_start(ctx->timer);
                    } else {
                        mp_menu_play_sound(0x1B);
                        mp_message_lists_reset();
                        func_L00_0070E3E0();
                        mp_lobby_state_clear();
                        mp_lobby_reset_pal(mp_session_pal);
                        goto leave;
                    }
                }
            } else {
            leave:
                ctx->next = 0xE;
            }
            handled = 1;
        }
        if (page->leaving) {
            ez_net_ctl_get_status(&page->request, page->result, 0x40);
            if (page->request.state == 5 || mp_net_timer_elapsed(ctx->timer) > 60000) {
                page->leaving = 0;
                ctx->next = 0xE;
            }
            handled = 1;
        }
    }
    if (slot == page->count) {
        show(page->items[10], 1);
        show(page->items[9], 1);
        page->items[8]->methods->description(page->items[8], text_get(0x23C6));
        show(page->items[8], 2);
    } else {
        show(page->items[10], 2);
        show(page->items[9], 2);
        page->items[8]->methods->description(page->items[8], text_get(0x2EE1));
        show(page->items[8], page->online ? 2 : 1);
    }
    return handled;
}
