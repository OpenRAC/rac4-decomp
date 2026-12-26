#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct MenuWidget MenuWidget;
typedef struct {
    u8 _p0[0x24];
    void (*set_state4)(MenuWidget *, s32, s32);
    void (*set_label)(MenuWidget *, s32);
    u8 _p2C[0x44 - 0x2C];
    u32 (*get_hint)(MenuWidget *);
    u8 _p48[0xE8 - 0x48];
    void (*set_text)(MenuWidget *, s32);
    u8 _pEC[0x10C - 0xEC];
    void (*f10C)(MenuWidget *, char *);
    u8 _p110[0x11C - 0x110];
    s32 (*get_width)(MenuWidget *, s32);
    f32 (*get_text_scale)(MenuWidget *);
} MenuWidgetVtable;
struct MenuWidget {
    u8 _p0[0x58];
    MenuWidgetVtable *vt;
};

typedef struct NetCtlStatus {
    u8 _p0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
} NetCtlStatus;

typedef struct NetSetupMenu {
    u8 _p0[0xB0];
    MenuWidget *items[10];
    u8 _pD8[0x230 - 0xD8];
    s32 focused_item;
    u8 _p234[0x240 - 0x234];
    s32 gui_id_base;
    u8 _p244[0x260 - 0x244];
    s32 state;
    s32 confirm_state;
    s32 alternate_confirm_state;
    s32 cancel_state;
    u8 f270;
    u8 _p271[0x1210 - 0x271];
    char config_name[0x33];
    u8 _p1243[0x1260 - 0x1243];
    s32 config_index;
    NetCtlStatus net_status;
    char message[0x100];
    s32 retry_time;
    s32 down_time;
    s32 start_time;
    u8 f13A8;
    s32 f13AC;
} NetSetupMenu;

typedef struct Type0 Type0;
typedef struct Type2 Type2;
typedef struct MpMenuManagerView {
    u8 _p0[0x118];
    s32 next_screen;
} MpMenuManagerView;
typedef struct Cfg {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 _pC[0x1C4 - 0xC];
    s32 f1C4;
} Cfg;
typedef struct NetConfigEntry {
    s32 f0;
    s32 f4;
    char f8[0x40];
    char f48[0x40];
    char f88[0x40];
} NetConfigEntry;
typedef struct L_c8 L_c8;

extern MpMenuManagerView *mp_menu_manager;
extern char net_setup_memory_card_device_path[];
extern char net_setup_ellipsis_reserve[];
extern char net_setup_ellipsis[];
extern char net_setup_line_break_text[];
extern char net_setup_config_list[];
extern char net_setup_config_properties[];
extern const s32 net_setup_no_config_text_id[];
extern const s32 net_setup_no_adapter_text_id[];
extern const s32 net_setup_load_error_15_text_id[];
extern const s32 net_setup_load_failed_text_id[];
extern const s32 net_setup_config_read_failed_text_id[];
extern const s32 net_setup_apply_failed_text_id[];
extern const s32 net_setup_timeout_text_id[];
extern const s32 net_setup_adapter_lost_text_id[];
extern const s32 net_setup_error_title_text_id[];
extern Cfg memcard_state_short[];

extern void *libc_memset(void *, s32, s32);
extern void libc_strcat(u8 *, u8 *);
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void flush_cache(s32);
extern s32 func_005D6FC8(void);
extern NetConfigEntry *ez_net_cnf_get_combination(L_c8 *list, s32 idx);
extern s32 net_config_get_properties(char *name0, char *name1, s32 buf);
extern s32 ez_net_ctl_set_properties(s32 arg0);
extern s32 net_ctl_up_interface(void);
extern s32 ez_net_ctl_get_status(NetCtlStatus *arg0, s32 arg1, s32 arg2);
extern s32 func_1E9A178(char *, s32, char *);
extern void func_L00_005BCB30(char *, s32);
extern void ucs2_to_charset_mp(void *a0, void *a1);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0069D028(s32, s32);
extern s32 mp_screen_set_selection(Type0 *arg0, s32 arg1, s32 arg2);
extern void mp_screen_set_hint(Type0 *arg0, u32 arg1);
extern s32 mp_net_timer_start(NetSetupMenu *arg0);
extern s32 mp_net_timer_elapsed(NetSetupMenu *arg0);
extern void mp_entry_alt();
extern s32 mp_milliseconds();
extern s32 text_fit_length(s32 arg0, s32 arg1, s32 arg2, f32 fparg0);
extern void mp_menu_play_sound(s32);

s32 net_setup_update_count[1] = {0};
u8 D_00220FF4 = 0;

/* Per-frame update of the network setup screen: a state machine in the field at 0x260 that waits
   for the network, lets the player pick a saved configuration, brings the interface up, shows
   errors and then leaves or goes on. Returns 1. */
s32 net_setup_menu_update(NetSetupMenu *menu, s32 input) {
    MpMenuManagerView *menu_state;
    char *config_name;
    u8 buf[0x200];

    net_setup_update_count[0]++;
    menu_state = mp_menu_manager;
    config_name = net_setup_memory_card_device_path;

    switch (menu->state) {
    case 1:
        menu->state = 2;
        break;
    case 2: {
        s32 now = mp_milliseconds(menu);

        if (memcard_state_short->f8 != 2) {
            menu->retry_time = 0;
            libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(net_setup_no_adapter_text_id[0]), 1);
            menu->state = 0xB;
            menu->confirm_state = 2;
            menu->alternate_confirm_state = 0;
            menu->cancel_state = 0xD;
        } else if (memcard_state_short->f1C4 != 0 && func_005D6FC8() != 6) {
            s32 r;

            if (menu->retry_time != 0 && now - menu->retry_time <= 1000) {
                break;
            }
            menu->retry_time = now;
            r = func_1E9A178(config_name, 6, net_setup_config_list);
            menu->f13AC = r;
            if (r > 0) {
                menu->state = 3;
                break;
            }
            if (r == -0xF) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_load_error_15_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else if (r == 0) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_no_config_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_load_failed_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            }
        }
        break;
    }
    case 3:
        if (memcard_state_short->f8 == 2) {
            s32 i;

            menu->config_index = -1;
            for (i = 1; i < 5; i++) {
                if (ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, i)->f0 >= 0) {
                    menu->config_index = i;
                    break;
                }
            }
            if (menu->config_index > 0) {
                menu->state = 4;
            } else {
                libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(net_setup_no_config_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else {
            libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(net_setup_adapter_lost_text_id[0]));
            menu->state = 0xB;
            menu->confirm_state = 2;
            menu->alternate_confirm_state = 0;
            menu->cancel_state = 0xD;
        }
        break;
    case 4:
        if (memcard_state_short->f8 != 2) {
            menu->state = 2;
            break;
        }
        if (input == 2) {
            s32 found = 0;
            s32 i;

            mp_menu_play_sound(0);
            for (i = 1; i < 5; i++) {
                s32 k = menu->config_index + i;

                if (k >= 5) {
                    k -= 4;
                }
                if (ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, k)->f0 >= 0) {
                    menu->config_index = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_no_config_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else if (input == 1) {
            s32 found = 0;
            s32 i;

            mp_menu_play_sound(0);
            for (i = 1; i < 5; i++) {
                s32 k = menu->config_index - i;

                if (k <= 0) {
                    k += 4;
                }
                if (ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, k)->f0 >= 0) {
                    menu->config_index = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_no_config_text_id[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else if (D_00220FF4 != 0 || input == 7) {
            menu->message[0] = 0;
            menu->f270 = 0;
            mp_menu_play_sound(0x64);
            menu->state = 5;
        } else if (input == 5) {
            mp_menu_play_sound(0x16);
            menu->state = 0xD;
            menu_state->next_screen = 0x2A;
        } else if (input == 8) {
            mp_menu_play_sound(0x65);
            mp_entry_alt(menu);
        }
        break;
    case 5: {
        NetConfigEntry *e = ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, menu->config_index);

        if (e != 0) {
            libc_strncpy(menu->config_name, e->f88, 0x31);
            menu->config_name[0x32] = 0;
        }
        if (net_config_get_properties(config_name, e->f8, (s32)net_setup_config_properties) < 0) {
            libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_config_read_failed_text_id[0]));
            menu->state = 0xB;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 5;
            menu->cancel_state = 0xD;
        } else {
            libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1193));
            menu->state = 6;
        }
        break;
    }
    case 6:
        menu->state = 7;
        break;
    case 7: {
        s32 now = mp_milliseconds(menu);
        s32 elapsed = (menu->down_time < 0) ? 0xBB8 : now - menu->down_time;

        if (elapsed >= 0xBB8) {
            menu->start_time = now;
            flush_cache(0);
            if (ez_net_ctl_set_properties((s32)net_setup_config_properties) == -1) {
                libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(net_setup_apply_failed_text_id[0]), menu->config_name);
                menu->state = 0xB;
                menu->confirm_state = 1;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else {
                net_ctl_up_interface();
                menu->state = 8;
            }
        }
        break;
    }
    case 8: {
        s32 elapsed;
        s32 n;
        s32 len;
        s32 i;
        s32 j;

        menu->items[9]->vt->set_text(menu->items[9], func_L00_005C9F50(0x2EB1));
        elapsed = mp_milliseconds(menu) - menu->start_time;
        ez_net_ctl_get_status(&menu->net_status, (s32)menu->message, 0x100);
        len = libc_strlen((u8 *)menu->message);
        n = len;
        if (len > 0x100) {
            n = 0x100;
        }
        j = 0;
        for (i = 0; i < n; i++) {
            buf[j++] = 0;
            buf[j++] = menu->message[i];
        }
        func_L00_005BCB30(menu->message, 0x100);
        ucs2_to_charset_mp(buf, menu->message);
        if (menu->net_status.f28 == 4) {
            if (menu->net_status.f2C == 0) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1285));
            } else if (menu->net_status.f2C == -0x12E) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1281));
            } else {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1281));
            }
        }
        if (menu->net_status.f30 == 3) {
            menu->state = 0xC;
        } else if (menu->net_status.f30 == 5) {
            menu->state = 9;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 7;
            menu->cancel_state = 0xD;
            menu->f13A8 = 0;
        } else if (elapsed > 0xEA60) {
            libc_strcpy(menu->message, (char *)func_L00_005C9F50(net_setup_timeout_text_id[0]));
            menu->state = 9;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 7;
            menu->cancel_state = 0xD;
            menu->f13A8 = 1;
        }
        if (input == 5) {
            mp_menu_play_sound(0x66);
            menu->state = 9;
            menu->confirm_state = 0xD;
        }
        break;
    }
    case 9:
        mp_net_timer_start(menu);
        menu->state = 0xA;
        break;
    case 10: {
        ez_net_ctl_get_status(&menu->net_status, (s32)buf, 0x100);
        if (menu->confirm_state == 0xD) {
            menu->state = 0xD;
        } else if (menu->net_status.f30 == 5 || mp_net_timer_elapsed(menu) > 0xEA60) {
            menu->state = 0xB;
        }
        break;
    }
    case 11:
        if ((menu->confirm_state != 0 || menu->alternate_confirm_state != 0) && input == 7) {
            if (menu->confirm_state != 0) {
                menu->state = menu->confirm_state;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0;
                menu->message[0] = 0;
            } else if (menu->alternate_confirm_state != 0) {
                menu->state = menu->alternate_confirm_state;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0;
                menu->message[0] = 0;
            }
        } else if (menu->cancel_state != 0 && input == 5) {
            mp_menu_play_sound(0x67);
            menu->state = menu->cancel_state;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 0;
            menu->cancel_state = 0;
            menu->message[0] = 0;
        } else if (input == 8) {
            mp_entry_alt(menu);
        }
        break;
    case 12:
    case 13:
        break;
    }

    func_L00_0069D028(menu->gui_id_base | 0x2D, 1);
    func_L00_0069D028(menu->gui_id_base | 0x2C, 0);
    menu->items[9]->vt->set_text(menu->items[9], func_L00_005C9F50(0x23C1));
    menu->items[9]->vt->set_state4(menu->items[9], 1, 0);
    menu->items[8]->vt->set_text(menu->items[8], func_L00_005C9F50(0x23C6));
    menu->items[8]->vt->set_state4(menu->items[8], 1, 0);
    menu->items[7]->vt->set_text(menu->items[7], func_L00_005C9F50(0x12C1));
    menu->items[7]->vt->set_state4(menu->items[7], 1, 0);

    switch (menu->state) {
    case 1:
        menu->items[0]->vt->set_text(menu->items[0], func_L00_005C9F50(0x12C0));
        break;
    case 2:
    case 3:
        menu->items[0]->vt->set_text(menu->items[0], func_L00_005C9F50(0x1193));
        break;
    case 4: {
        s32 i;

        menu->items[0]->vt->set_text(menu->items[0], func_L00_005C9F50(0x1194));
        menu->items[9]->vt->set_state4(menu->items[9], 2, 0);
        menu->items[8]->vt->set_state4(menu->items[8], 2, 0);
        menu->items[7]->vt->set_state4(menu->items[7], 2, 0);
        for (i = 0; i < 4; i++) {
            s32 k = i + 1;
            NetConfigEntry *e;

            e = ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, k);
            if (e->f0 >= 0) {
                s32 len;
                s32 cut;
                f32 width;

                libc_memset(buf, 0, 0x50);
                len = libc_strlen((u8 *)e->f48);
                width = menu->items[k]->vt->get_text_scale(menu->items[k]);
                cut = text_fit_length((s32)e->f48, menu->items[k]->vt->get_width(menu->items[k], menu->gui_id_base), (s32)net_setup_ellipsis_reserve, width);
                libc_strncpy((char *)buf, e->f48, cut);
                if (cut < len) {
                    libc_strcat(buf, (u8 *)net_setup_ellipsis);
                }
                menu->items[k]->vt->set_label(menu->items[k], (s32)buf);
                menu->items[k]->vt->set_state4(menu->items[k], 4, 0);
            } else {
                menu->items[k]->vt->set_label(menu->items[k], func_L00_005C9F50(0x2EB0));
                menu->items[k]->vt->set_state4(menu->items[k], 3, 0);
            }
        }
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        menu->items[0]->vt->set_text(menu->items[0], (s32)menu->message);
        if (menu->state == 8) {
            menu->items[9]->vt->set_text(menu->items[9], func_L00_005C9F50(0xCD5));
            menu->items[9]->vt->set_state4(menu->items[9], 2, 0);
        }
        break;
    case 11:
        func_L00_0069D028(menu->gui_id_base | 0x2C, 1);
        menu->items[0]->vt->set_text(menu->items[0], func_L00_005C9F50(net_setup_error_title_text_id[0]));
        menu->items[0]->vt->f10C(menu->items[0], net_setup_line_break_text);
        menu->items[0]->vt->f10C(menu->items[0], menu->message);
        menu->items[9]->vt->set_text(menu->items[9], func_L00_005C9F50(0x2EB1));
        menu->items[9]->vt->set_state4(menu->items[9], 2, 0);
        menu->items[8]->vt->set_text(menu->items[8], func_L00_005C9F50(0x125D));
        menu->items[8]->vt->set_state4(menu->items[8], 2, 0);
        menu->items[7]->vt->set_state4(menu->items[7], 2, 0);
        menu->items[1]->vt->set_label(menu->items[1], func_L00_005C9F50(0x2EB0));
        menu->items[1]->vt->set_state4(menu->items[1], 3, 0);
        menu->items[2]->vt->set_label(menu->items[2], func_L00_005C9F50(0x2EB0));
        menu->items[2]->vt->set_state4(menu->items[2], 3, 0);
        menu->items[3]->vt->set_label(menu->items[3], func_L00_005C9F50(0x2EB0));
        menu->items[3]->vt->set_state4(menu->items[3], 3, 0);
        menu->items[4]->vt->set_label(menu->items[4], func_L00_005C9F50(0x2EB0));
        menu->items[4]->vt->set_state4(menu->items[4], 3, 0);
        break;
    case 12:
    case 13:
        break;
    }

    if (menu->state == 0xD) {
        menu->state = 1;
        menu_state->next_screen = 0x2A;
    } else if (menu->state == 0xC) {
        mp_menu_play_sound(0x17);
        menu_state->next_screen = 0xD;
    }
    if (menu->config_index > 0) {
        NetConfigEntry *e;

        mp_screen_set_selection((Type0 *)menu, menu->config_index, 0);
        e = ez_net_cnf_get_combination((L_c8 *)net_setup_config_list, menu->config_index);
        if (e != 0) {
            menu->items[5]->vt->set_text(menu->items[5], (s32)e->f88);
        }
    } else {
        mp_screen_set_selection((Type0 *)menu, -1, 0);
    }
    if (menu->focused_item != -1) {
        mp_screen_set_hint((Type0 *)menu, menu->items[menu->focused_item]->vt->get_hint(menu->items[menu->focused_item]));
    } else {
        mp_screen_set_hint((Type0 *)menu, -1);
    }
    return 1;
}
