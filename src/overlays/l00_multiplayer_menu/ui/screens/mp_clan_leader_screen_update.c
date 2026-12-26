#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x20];
    void (*setState)(Item *, s32, s32);
    void (*setLook)(Item *, s32, s32);
    void (*setText)(Item *, char *);
    u8 pad2C[0x44 - 0x2C];
    s32 (*getHint)(Item *);
    u8 pad48[0x8C - 0x48];
    s32 (*getFirst)(Item *);
    s32 (*getShown)(Item *);
    s32 (*getCount)(Item *);
    u8 pad98[0xA8 - 0x98];
    s32 (*getRow)(Item *);
    u8 padAC[0xE8 - 0xAC];
    void (*setLabel)(Item *, char *);
} Methods;

struct Item {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x50];
    Methods *methods;
};

typedef struct {
    u8 pad0[0xB0];
    Item *items[(0x230 - 0xB0) / 4];
    s32 focus;
    u8 moved;
    u8 pad235[0x240 - 0x235];
    s32 look;
    u8 pad244[0x260 - 0x244];
    u8 stale;
    u8 pad261[0x268 - 0x261];
    s32 count;
    s32 ids[66];
    char *names[65];
    s32 member;
} Menu;

typedef struct {
    u8 pad0[0xD8];
    void *details;
    u8 padDC[0x118 - 0xDC];
    s32 page;
    s32 back;
} View;

typedef struct {
    u8 pad0[0x34];
    s32 *self;
    u8 pad38[4];
    s32 *clan;
    u8 pad40[0x60 - 0x40];
    void *cities;
    u8 pad64[4];
    u8 *words;
} Session;

typedef struct {
    s32 w[8];
} Answer;

typedef struct {
    u8 pad0[0x34];
    s32 id;
    u8 pad38[0x144 - 0x38];
    char tag[8];
} Profile;

extern Session *mp_session;
extern View *mp_menu_manager;
extern Profile online_session_state;
extern s32 mp_clan_challenge_game;
extern s32 mp_clan_challenge_target;
extern u8 mp_clan_incoming_challenge_prompted;
extern u8 mp_clan_challenge_accept_notice_pending;
extern u8 mp_clan_challenge_decline_notice_pending;
extern u8 mp_clan_challenge_reply_text_notice_pending;

extern char *text_get(s32);
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void mp_clan_challenge_cancel(void);
extern void mp_clan_challenge_clear_incoming(void);
extern void mp_clan_challenge_clear_replies(void);
extern void mp_clan_challenge_show_confirm(void);
extern void mp_clan_challenge_show_notices(void);
extern void mp_clan_send_disband_message(s32);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 mp_menu_show_choice_box(void *, char *, char **, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(void *, s32);
extern void mp_screen_set_hint(void *, u32);
extern s32 mp_clan_leader_screen_switch_buttons(void *, s32);
extern s32 mp_clan_leader_screen_check(void *);
extern void mp_clan_leader_member_list_refresh(void *);
extern void mp_clan_leader_header_refresh(void *);
extern void mp_clan_leader_screen_update_selected_member(void *);
extern void mp_clan_leader_screen_challenge_clan(void *);
extern void mp_player_details_set_player(void *, s32, u8);
extern void mp_menu_play_sound(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_clan_refresh(void *, s32);
extern s32 mp_clan_disband(void *);
extern s32 mp_clan_transfer_leadership(void *, s32, char *);
extern s32 mp_clan_remove_member(void *, s32);
extern s32 mp_clan_set_tag(s32 *, char *, Answer *);
extern s32 mp_channel_join_clan_chat(void *, s32, s32 *);
extern s32 mp_news_check_text(u8 *, char *, s32);

/* Whether another clan has challenged this one. */
static __inline__ u8 is_challenged(void) {
    u8 challenged;

    return challenged = mp_clan_challenge_target != -1 && mp_clan_challenge_game != -1;
}

/* Whether this clan's own challenge is still being sent. */
static __inline__ u8 is_sending(void) {
    u8 sending;

    return sending = mp_clan_challenge_accept_notice_pending != 0 || mp_clan_challenge_decline_notice_pending != 0 || mp_clan_challenge_reply_text_notice_pending != 0;
}

/* Handles one button on the page of the clan's leader and tells whether it was used. Button 7 acts on the chosen item: a member's details, the clan's city, the clan's tag, two other pages, a challenge, or leaving the clan to another member or for good. Button 8 on a member asks before the member is removed. The buffers for the clan's tag stand in blocks of their own, so that they share their place on the stack. */
s32 mp_clan_leader_screen_update(Menu *menu, s32 button) {
    View *view = mp_menu_manager;
    s32 *clan = mp_session->clan;
    u8 *words = mp_session->words;
    s32 look;

    {
        s32 shown = menu->items[3]->methods->getShown(menu->items[3]);
        s32 first = menu->items[3]->methods->getFirst(menu->items[3]);
        s32 count = menu->items[3]->methods->getCount(menu->items[3]);

        mp_menu_scrollbar_place(shown, first, count, menu->look | 0x27, menu->look | 0x28, menu->look | 0x26, menu->look | 0x25, menu->look | 0x23);
    }
    if (menu->focus != -1) {
        mp_screen_set_hint(menu, menu->items[menu->focus]->methods->getHint(menu->items[menu->focus]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    mp_clan_leader_header_refresh(menu);
    mp_clan_leader_member_list_refresh(menu);
    mp_clan_leader_screen_update_selected_member(menu);
    if (mp_clan_leader_screen_check(menu)) {
        return 1;
    }
    look = menu->items[10]->state == 2 ? 2 : 4;
    if (is_challenged()) {
        menu->items[11]->methods->setText(menu->items[11], text_get(0x341B));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    } else if (mp_clan_incoming_challenge_prompted != 0 || is_sending()) {
        menu->items[11]->methods->setText(menu->items[11], text_get(0x341C));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    } else {
        menu->items[11]->methods->setText(menu->items[11], text_get(0x341A));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    }
    if (mp_clan_leader_screen_switch_buttons(menu, button)) {
        return 1;
    }
    if (mp_screen_input_selected_widget(menu, button)) {
        return 1;
    }
    if (menu->focus == 3 && menu->items[3]->methods->getRow(menu->items[3]) != 0) {
        menu->items[18]->methods->setState(menu->items[18], 2, 0);
    } else {
        menu->items[18]->methods->setState(menu->items[18], 1, 0);
    }
    if (button == 7) {
        switch (menu->focus) {
        case 3:
            if (menu->member >= 0) {
                mp_menu_play_sound(5);
                mp_player_details_set_player(view->details, menu->member, 1);
                view->page = 29;
            }
            return 1;
        case 10: {
            s32 id = *clan;
            s32 city;

            if (id != -1) {
                mp_menu_play_sound(0x38);
                if (mp_channel_join_clan_chat(mp_session->cities, id, &city)) {
                    view->page = 10;
                }
            }
            return 1;
        }
        case 13: {
            {
                char typed[16];
                char *tag = online_session_state.tag;

                libc_strcpy(typed, tag);
                mp_menu_play_sound(0xA6);
                if (mp_menu_show_text_entry(view, text_get(0x168F), typed, 0, 5, 0, 0, 0, 1) != 2) {
                    mp_menu_play_sound(0xA7);
                    if (libc_strlen(typed) == 0 || mp_news_check_text(words, typed, 0)) {
                        Answer answer;

                        if (mp_clan_set_tag(clan, typed, &answer)) {
                            {
                                char label[16];

                                libc_strncpy(tag, typed, 5);
                                tag[5] = 0;
                                libc_sprintf(label, "[%s]", typed);
                                menu->items[9]->methods->setLabel(menu->items[9], label);
                            }
                        } else if (answer.w[6] == -939) {
                            {
                                char message[0x40];

                                libc_sprintf(message, text_get(0x3644), typed);
                                mp_menu_show_message_box(view, "", message, 4, 0, 0, 0, 0.6f);
                            }
                        } else if (answer.w[6] == -938) {
                            online_session_state.tag[0] = 0;
                            menu->items[9]->methods->setLabel(menu->items[9], "");
                            mp_clan_set_tag(clan, 0, 0);
                            if (mp_clan_set_tag(clan, typed, &answer)) {
                                {
                                    char label[16];

                                    libc_strncpy(tag, typed, 5);
                                    online_session_state.tag[5] = 0;
                                    libc_sprintf(label, "[%s]", typed);
                                    menu->items[9]->methods->setLabel(menu->items[9], label);
                                }
                            } else if (answer.w[6] == -939) {
                                char message[0x40];

                                libc_sprintf(message, text_get(0x3644), typed);
                                mp_menu_show_message_box(view, "", message, 4, 0, 0, 0, 0.6f);
                            } else {
                                mp_menu_show_message_box(view, "", text_get(0x3643), 4, 0, 0, 0, 0.6f);
                            }
                        } else {
                            mp_menu_show_message_box(view, "", text_get(0x3643), 4, 0, 0, 0, 0.6f);
                        }
                    }
                } else {
                    mp_menu_play_sound(0xA8);
                }
            }
            return 1;
        }
        case 14:
            mp_menu_play_sound(0x3C);
            view->page = 9;
            return 1;
        case 12:
            mp_menu_play_sound(0x3A);
            view->page = 6;
            return 1;
        case 11:
            if (is_challenged()) {
                mp_menu_play_sound(0xA5);
                mp_clan_challenge_cancel();
            } else if (mp_clan_incoming_challenge_prompted != 0) {
                mp_clan_challenge_show_confirm();
                mp_clan_challenge_clear_incoming();
            } else if (is_sending()) {
                mp_clan_challenge_show_notices();
                mp_clan_challenge_clear_replies();
            } else {
                mp_clan_leader_screen_challenge_clan(menu);
            }
            return 1;
        case 15: {
            s32 choice = 0;

            if (menu->count >= 2) {
                char *rows[2] = { text_get(0xFD2), text_get(0x1706) };

                choice = mp_menu_show_choice_box(view, "", rows, 2, 0, 0, 1);
            }
            if (choice == 0) {
                char *title = text_get(0x1037);

                if (mp_menu_show_message_box(view, title, text_get(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                    s32 i;

                    for (i = 0; i < menu->count; i++) {
                        if (menu->ids[i] != online_session_state.id) {
                            mp_clan_send_disband_message(menu->ids[i]);
                        }
                    }
                    mp_clan_disband(clan);
                    mp_clan_refresh(clan, 0);
                    view->back = 7;
                    online_session_state.tag[0] = 0;
                    return 1;
                }
            } else if (choice == 1) {
                s32 row = mp_menu_show_choice_box(view, text_get(0x1707), &menu->names[1], menu->count - 1, 0, 0, 1);

                if (row >= 0) {
                    mp_clan_transfer_leadership(clan, menu->ids[row + 1], menu->names[row]);
                    mp_clan_refresh(clan, 0);
                    view->back = 5;
                    return 1;
                }
            }
            break;
        }
        }
    }
    if (button >= 1 && button <= 4) {
        mp_menu_play_sound(5);
        menu->moved = 1;
    }
    if (button == 8 && menu->focus == 3 && menu->member >= 0 && menu->member != *mp_session->self) {
        u8 question[0x80];
        u8 joined[0x50];
        s32 answer;

        libc_sprintf((char *)question, text_get(0x1038), "");
        {
            s32 from = 0;
            s32 to = 0;

            for (from = 0; from < 0x4F; from++) {
                while (question[from] == ' ' && question[from + 1] == ' ') {
                    from++;
                }
                joined[to++] = question[from];
            }
            for (; to < 0x50; to++) {
                joined[to] = 0;
            }
        }
        answer = mp_menu_show_message_box(view, (char *)question, text_get(0x1031), 3, 0, 0, 0, 0.6f);
        if (answer == 1) {
            mp_clan_remove_member(mp_session->clan, menu->member);
            menu->stale = answer;
        }
        return 1;
    }
    if (menu->focus != -1) {
        mp_screen_set_hint(menu, menu->items[menu->focus]->methods->getHint(menu->items[menu->focus]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return 0;
}
