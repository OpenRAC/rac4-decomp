/* cflags: -G16 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[0x88 - 0x24];
    void (*set_first_visible)(Widget *, s32);
    s32 (*get_visible_rows)(Widget *);
    s32 (*get_first_visible)(Widget *);
    s32 (*get_item_count)(Widget *);
    u8 _p98[0xE8 - 0x98];
    void (*set_text)(Widget *, s32);
    u8 _pEC[0x10C - 0xEC];
    void (*append_text)(Widget *, u8 *);
    u8 _p110[0x124 - 0x110];
    s32 (*is_at_top)(Widget *);
    s32 (*is_at_bottom)(Widget *);
} WidgetMethods;
struct Widget {
    u8 _p0[0x58];
    WidgetMethods *vt;
};

typedef struct {
    u8 _p0[0xB0];
    Widget *items[7];
    u8 _pCC[0x240 - 0xCC];
    s32 gui_id_base;
} SignOnScreen;

typedef struct {
    s32 type;
    s32 code;
    s32 f8;
    s32 fC;
} Status;

typedef struct {
    s32 f0;
    u8 *f4;
    s32 f8;
    void *fC;
    s32 f10;
} Setup;

typedef struct {
    s32 magic;
    void *f4;
    void *f8;
} Request;

typedef struct {
    u8 _p0[0x2E0];
    u8 f2E0;
} Login;

typedef struct {
    u8 _p0[0x9C];
    void *net_timer;
    u8 _pA0[0xE0 - 0xA0];
    Login *fE0;
    u8 _pE4[0x118 - 0xE4];
    s32 next_screen;
} MpMenuManager;

extern MpMenuManager *mp_menu_manager;
extern u8 D_00211FC8[];
extern Request mp_signon_dnas_request;
extern s32 D_0021DC10;
extern u8 D_002210A4;
extern u8 mp_signon_line_break_text[];
extern s32 dnas_signon_state;
extern Status mp_signon_dnas_status;
extern Status mp_signon_dnas_last_status;
extern s32 mp_signon_dnas_error;
extern s32 mp_signon_dnas_failed_step;
extern char *mp_signon_dnas_proxy_host;
extern u16 mp_signon_dnas_proxy_port;
extern u8 mp_signon_network_status_text[];
extern u8 mp_signon_message_text[];
extern u8 mp_signon_work_buffer[];

extern s32 libc_memcmp(void *, void *, s32);
extern void *libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern void func_L00_005C29E0(void *, void *, s32);
extern s32 dnas_init(Setup *, s32, s32, s32, s32 *);
extern s32 dnas_auth(Request *);
extern s32 dnas_shutdown(void);
extern s32 dnas_abort(void);
extern s32 dnas_status(Status *);
extern s32 dnas_proxy(s32, char *, u16);
extern s32 dnas_get_proxy(s32 *, u8 *, s32, u16 *);
extern void menu_table_entry_format(SignOnScreen *, Status *, u8 *);
extern s32 mp_net_timer_start(void *);
extern s32 mp_net_timer_elapsed(void *);
extern void mp_menu_play_sound(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);

u8 D_00221098[8] = {0x19, 0x43, 0xEB, 0x60, 0x0D, 0xA9, 0xA0, 0x8A};
s32 D_002210A0 = 60;

/* Starts the check, with the time limit only if there is one. */
static __inline__ s32 start_check(Setup *setup, s32 *limits) {
    if (D_002210A0 > 0) {
        return dnas_init(setup, 0x30, 0, 0, limits);
    }
    return dnas_init(setup, 0x30, 0, 0, NULL);
}

/* Steps the sign-on check at `dnas_signon_state` (start, proxy, request, wait, error, close, done) with the message msg, shows
 * the texts and widgets of the new state, and names the next screen once the check is over. */
s32 mp_signon_screen_update(SignOnScreen *s, s32 msg) {
    switch (dnas_signon_state) {
    case 0: {
        s32 result;

        {
            Setup setup;
            s32 limits[2];

            libc_memset(&mp_signon_dnas_status, 0, sizeof(Status));
            libc_memset(&mp_signon_dnas_last_status, 0, sizeof(Status));
            libc_memset(&setup, 0, sizeof(Setup));
            setup.f0 = 1;
            setup.fC = mp_signon_work_buffer;
            setup.f10 = 0x10000;
            setup.f4 = D_00221098;
            setup.f8 = 8;
            if (D_002210A0 > 0) {
                libc_memset(limits, 0, sizeof(limits));
                limits[0] = D_002210A0;
                limits[1] = 0x20;
            }
            result = start_check(&setup, limits);
            if (result < 0) {
                mp_menu_play_sound(0x62);
                dnas_signon_state = 8;
                mp_signon_dnas_error = result;
                mp_signon_dnas_failed_step = 0;
                dnas_shutdown();
            } else if (D_002210A4 != 0) {
                dnas_signon_state = 1;
            } else {
                dnas_signon_state = 2;
            }
            s->items[5]->vt->set_state(s->items[5], 1, 0);
        }
        break;
    }
    case 1: {
        u8 name[0x100];
        u16 port;
        s32 mode;
        s32 result;

        result = dnas_proxy(1, mp_signon_dnas_proxy_host, mp_signon_dnas_proxy_port);
        if (result < 0) {
            mp_menu_play_sound(0x62);
            dnas_signon_state = 8;
            mp_signon_dnas_failed_step = 1;
            mp_signon_dnas_error = result;
        } else {
            dnas_get_proxy(&mode, name, sizeof(name), &port);
            dnas_signon_state = 2;
        }
        break;
    }
    case 2: {
        s32 result;

        mp_signon_dnas_request.magic = 0x3C3360AB;
        mp_signon_dnas_request.f4 = D_00211FC8;
        mp_signon_dnas_request.f8 = &D_0021DC10;
        D_0021DC10 = 0;
        result = dnas_auth(&mp_signon_dnas_request);
        if (result < 0) {
            mp_menu_play_sound(0x62);
            dnas_signon_state = 8;
            mp_signon_dnas_failed_step = 2;
            mp_signon_dnas_error = result;
        } else {
            dnas_signon_state = 3;
        }
        break;
    }
    case 3: {
        s32 error;
        s32 result = dnas_status(&mp_signon_dnas_status);

        if (result < 0) {
            mp_menu_play_sound(0x62);
            dnas_signon_state = 8;
            mp_signon_dnas_failed_step = 2;
            mp_signon_dnas_error = result;
            break;
        }
        if (libc_memcmp(&mp_signon_dnas_last_status, &mp_signon_dnas_status, sizeof(Status)) != 0) {
            s32 type = mp_signon_dnas_status.type;

            if (type == 5) {
                dnas_signon_state = 9;
                dnas_shutdown();
            } else if (type == 6 || type == 7) {
                mp_menu_play_sound(0x62);
                dnas_signon_state = 4;
                mp_signon_dnas_failed_step = 2;
                menu_table_entry_format(s, &mp_signon_dnas_status, mp_signon_message_text);
            }
        }
        mp_signon_dnas_last_status = mp_signon_dnas_status;
        if (dnas_signon_state == 3 && msg == 5) {
            mp_menu_play_sound(0x60);
            error = dnas_abort();
            if (error < 0) {
                mp_menu_play_sound(0x62);
                dnas_signon_state = 8;
                mp_signon_dnas_failed_step = 2;
                mp_signon_dnas_error = error;
            }
            dnas_signon_state = 5;
        }
        break;
    }
    case 5: {
        s32 result = dnas_status(&mp_signon_dnas_status);

        if (result < 0) {
            mp_menu_play_sound(0x62);
            dnas_signon_state = 8;
            mp_signon_dnas_failed_step = 2;
            mp_signon_dnas_error = result;
            break;
        }
        if (libc_memcmp(&mp_signon_dnas_last_status, &mp_signon_dnas_status, sizeof(Status)) != 0) {
            s32 type = mp_signon_dnas_status.type;

            if (type == 5) {
                dnas_signon_state = 9;
                dnas_shutdown();
            } else if (type == 6 || type == 7) {
                dnas_signon_state = 4;
                mp_signon_dnas_failed_step = 2;
                menu_table_entry_format(s, &mp_signon_dnas_status, mp_signon_message_text);
            } else if (type == 2) {
                dnas_signon_state = 6;
                mp_signon_dnas_failed_step = 10;
                dnas_shutdown();
            }
        }
        break;
    }
    case 8: {
        s32 result = mp_signon_dnas_error;

        if (result >= -0x194 && result < -0x190) {
            dnas_signon_state = 4;
            mp_signon_dnas_failed_step = 2;
            mp_signon_dnas_status.type = 6;
            mp_signon_dnas_status.code = result;
            menu_table_entry_format(s, &mp_signon_dnas_status, mp_signon_message_text);
        } else {
            dnas_signon_state = 4;
            mp_signon_dnas_failed_step = 4;
            libc_strcpy(mp_signon_message_text, text_get(0x11B1));
            libc_strcpy(mp_signon_message_text + 0x50, text_get(0x11B1));
            libc_strcpy(mp_signon_message_text + 0xF0, text_get(0x11B1));
        }
        break;
    }
    case 4:
        if (msg == 1 || msg == 14) {
            if (s->items[1]->vt->is_at_top(s->items[1]) == 0) {
                mp_menu_play_sound(0x63);
            }
            s->items[1]->vt->set_first_visible(s->items[1], s->items[1]->vt->get_first_visible(s->items[1]) - 1);
            return 1;
        } else if (msg == 2 || msg == 15) {
            if (s->items[1]->vt->is_at_bottom(s->items[1]) == 0) {
                mp_menu_play_sound(0x63);
            }
            s->items[1]->vt->set_first_visible(s->items[1], s->items[1]->vt->get_first_visible(s->items[1]) + 1);
            return 1;
        } else if (msg == 7) {
            mp_menu_play_sound(0x61);
            dnas_signon_state = mp_signon_dnas_failed_step;
        } else if (msg == 5) {
            mp_menu_play_sound(0x60);
            dnas_signon_state = 6;
            mp_signon_dnas_failed_step = 11;
            dnas_shutdown();
        }
        break;
    case 6:
        mp_net_timer_start(mp_menu_manager->net_timer);
        dnas_signon_state = 7;
        break;
    case 7: {
        s32 state[16];
        char message[0x40];
        void *timer = mp_menu_manager->net_timer;

        ez_net_ctl_get_status(state, message, 0x40);
        func_L00_005C29E0(mp_signon_network_status_text, message, 0x40);
        if (state[12] == 5) {
            dnas_signon_state = mp_signon_dnas_failed_step;
        } else if (mp_net_timer_elapsed(timer) > 0xEA60) {
            dnas_signon_state = mp_signon_dnas_failed_step;
        }
        break;
    }
    case 9:
        dnas_signon_state = 12;
        break;
    case 10:
    case 11:
    case 12:
        break;
    }

    switch (dnas_signon_state) {
    case 0:
    case 1:
    case 2:
        s->items[0]->vt->set_state(s->items[0], 2, 0);
        s->items[1]->vt->set_text(s->items[1], text_get(0x11AD));
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 2, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 1, 0);
        s->items[6]->vt->set_state(s->items[6], 1, 0);
        break;
    case 3:
        s->items[0]->vt->set_state(s->items[0], 2, 0);
        s->items[1]->vt->set_text(s->items[1], text_get(0x11AD));
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 2, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 1, 0);
        s->items[6]->vt->set_state(s->items[6], 2, 0);
        break;
    case 4:
        s->items[0]->vt->set_state(s->items[0], 2, 0);
        s->items[1]->vt->set_text(s->items[1], (s32)mp_signon_message_text);
        s->items[1]->vt->append_text(s->items[1], mp_signon_line_break_text);
        s->items[1]->vt->append_text(s->items[1], mp_signon_message_text + 0x50);
        s->items[1]->vt->append_text(s->items[1], mp_signon_line_break_text);
        s->items[1]->vt->append_text(s->items[1], mp_signon_message_text + 0xF0);
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 2, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 2, 0);
        s->items[6]->vt->set_state(s->items[6], 2, 0);
        break;
    case 5:
        s->items[0]->vt->set_state(s->items[0], 1, 0);
        s->items[1]->vt->set_text(s->items[1], text_get(0x11AF));
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 1, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 1, 0);
        s->items[6]->vt->set_state(s->items[6], 1, 0);
        break;
    case 6:
        s->items[0]->vt->set_state(s->items[0], 1, 0);
        s->items[1]->vt->set_text(s->items[1], text_get(0x11B0));
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 1, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 1, 0);
        s->items[6]->vt->set_state(s->items[6], 1, 0);
        break;
    case 7:
        s->items[0]->vt->set_state(s->items[0], 1, 0);
        s->items[1]->vt->set_text(s->items[1], text_get(0x11B0));
        s->items[1]->vt->append_text(s->items[1], mp_signon_line_break_text);
        s->items[1]->vt->append_text(s->items[1], mp_signon_network_status_text);
        s->items[1]->vt->set_state(s->items[1], 2, 0);
        gui_element_set_visible(s->gui_id_base | 7, 1);
        gui_element_set_visible(s->gui_id_base | 8, 1);
        gui_element_set_visible(s->gui_id_base | 6, 1);
        gui_element_set_visible(s->gui_id_base | 3, 1);
        gui_element_set_visible(s->gui_id_base | 2, 1);
        gui_element_set_visible(s->gui_id_base | 5, 1);
        gui_element_set_visible(s->gui_id_base | 4, 1);
        s->items[2]->vt->set_state(s->items[2], 1, 0);
        s->items[4]->vt->set_state(s->items[4], 1, 0);
        s->items[5]->vt->set_state(s->items[5], 1, 0);
        s->items[6]->vt->set_state(s->items[6], 1, 0);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }

    if (dnas_signon_state == 10 || dnas_signon_state == 11) {
        mp_menu_play_sound(0x18);
        mp_menu_manager->next_screen = 14;
    } else if (dnas_signon_state == 12) {
        mp_menu_manager->fE0->f2E0 = 1;
        mp_menu_play_sound(0x19);
        mp_menu_manager->next_screen = 31;
    }
    {
        s32 first = s->items[1]->vt->get_first_visible(s->items[1]);
        s32 visible = s->items[1]->vt->get_visible_rows(s->items[1]);
        s32 total = s->items[1]->vt->get_item_count(s->items[1]);

        mp_menu_scrollbar_place(first, visible, total, s->gui_id_base | 7, s->gui_id_base | 8, s->gui_id_base | 6, s->gui_id_base | 5, s->gui_id_base | 3);
    }
    return 1;
}
