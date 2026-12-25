#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct VObj VObj;
typedef struct {
    u8 _p0[0x24];
    void (*f24)(VObj *, s32, s32);
    void (*f28)(VObj *, s32);
    u8 _p2C[0x44 - 0x2C];
    u32 (*f44)(VObj *);
    u8 _p48[0xE8 - 0x48];
    void (*fE8)(VObj *, s32);
    u8 _pEC[0x10C - 0xEC];
    void (*f10C)(VObj *, char *);
    u8 _p110[0x11C - 0x110];
    s32 (*f11C)(VObj *, s32);
    f32 (*f120)(VObj *);
} VT;
struct VObj {
    u8 _p0[0x58];
    VT *vt;
};

typedef struct Type1 {
    u8 _p0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
} Type1;

typedef struct Obj {
    u8 _p0[0xB0];
    VObj *items[10];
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
    char f1210[0x33];
    u8 _p1243[0x1260 - 0x1243];
    s32 config_index;
    Type1 f1264;
    char message[0x100];
    s32 retry_time;
    s32 down_time;
    s32 start_time;
    u8 f13A8;
    s32 f13AC;
} Obj;

typedef struct Type0 Type0;
typedef struct Type2 Type2;
typedef struct Ctx {
    u8 _p0[0x118];
    s32 f118;
} Ctx;
typedef struct Cfg {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 _pC[0x1C4 - 0xC];
    s32 f1C4;
} Cfg;
typedef struct E_c8 {
    s32 f0;
    s32 f4;
    char f8[0x40];
    char f48[0x40];
    char f88[0x40];
} E_c8;
typedef struct L_c8 L_c8;

extern Ctx *mp_menu_manager;
extern char D_00221000[];
extern char D_00221008[];
extern char D_00221010[];
extern char D_00221018[];
extern char D_003F4400[];
extern char D_003F4C00[];
extern const s32 D_004BC490[];
extern const s32 D_004BC494[];
extern const s32 D_004BC498[];
extern const s32 D_004BC49C[];
extern const s32 D_004BC4A0[];
extern const s32 D_004BC4A4[];
extern const s32 D_004BC4A8[];
extern const s32 D_004BC4B0[];
extern const s32 D_004BC4B4[];
extern Cfg D_171948[];

extern void *libc_memset(void *, s32, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_00126E20(s32);
extern s32 func_005D6FC8(void);
extern E_c8 *ez_net_cnf_get_combination(L_c8 *list, s32 idx);
extern s32 func_01E9A360(char *name0, char *name1, s32 buf);
extern s32 ez_net_ctl_set_properties(s32 arg0);
extern s32 func_01E9A738(void);
extern s32 ez_net_ctl_get_status(Type1 *arg0, s32 arg1, s32 arg2);
extern s32 func_1E9A178(char *, s32, char *);
extern void func_L00_005BCB30(char *, s32);
extern void ucs2_to_charset_mp(void *a0, void *a1);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0069D028(s32, s32);
extern s32 mp_screen_set_selection(Type0 *arg0, s32 arg1, s32 arg2);
extern void func_L00_0071BA48(Type0 *arg0, u32 arg1);
extern s32 func_L00_00733B68(Obj *arg0);
extern s32 func_L00_00733BA8(Obj *arg0);
extern void mp_entry_alt();
extern s32 mp_milliseconds();
extern s32 text_fit_length(s32 arg0, s32 arg1, s32 arg2, f32 fparg0);
extern void func_L00_007647B0(s32);

s32 net_setup_update_count[1] = {0};
u8 D_00220FF4 = 0;

/* Per-frame update of the network setup screen: a state machine in the field at 0x260 that waits
   for the network, lets the player pick a saved configuration, brings the interface up, shows
   errors and then leaves or goes on. Returns 1. */
s32 net_setup_menu_update(Obj *menu, s32 input) {
    Ctx *menu_state;
    char *config_name;
    u8 buf[0x200];

    net_setup_update_count[0]++;
    menu_state = mp_menu_manager;
    config_name = D_00221000;

    switch (menu->state) {
    case 1:
        menu->state = 2;
        break;
    case 2: {
        s32 now = mp_milliseconds(menu);

        if (D_171948->f8 != 2) {
            menu->retry_time = 0;
            libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(D_004BC494[0]), 1);
            menu->state = 0xB;
            menu->confirm_state = 2;
            menu->alternate_confirm_state = 0;
            menu->cancel_state = 0xD;
        } else if (D_171948->f1C4 != 0 && func_005D6FC8() != 6) {
            s32 r;

            if (menu->retry_time != 0 && now - menu->retry_time <= 1000) {
                break;
            }
            menu->retry_time = now;
            r = func_1E9A178(config_name, 6, D_003F4400);
            menu->f13AC = r;
            if (r > 0) {
                menu->state = 3;
                break;
            }
            if (r == -0xF) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC498[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else if (r == 0) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC490[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC49C[0]));
                menu->state = 0xB;
                menu->confirm_state = 2;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            }
        }
        break;
    }
    case 3:
        if (D_171948->f8 == 2) {
            s32 i;

            menu->config_index = -1;
            for (i = 1; i < 5; i++) {
                if (ez_net_cnf_get_combination((L_c8 *)D_003F4400, i)->f0 >= 0) {
                    menu->config_index = i;
                    break;
                }
            }
            if (menu->config_index > 0) {
                menu->state = 4;
            } else {
                libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(D_004BC490[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else {
            libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(D_004BC4B0[0]));
            menu->state = 0xB;
            menu->confirm_state = 2;
            menu->alternate_confirm_state = 0;
            menu->cancel_state = 0xD;
        }
        break;
    case 4:
        if (D_171948->f8 != 2) {
            menu->state = 2;
            break;
        }
        if (input == 2) {
            s32 found = 0;
            s32 i;

            func_L00_007647B0(0);
            for (i = 1; i < 5; i++) {
                s32 k = menu->config_index + i;

                if (k >= 5) {
                    k -= 4;
                }
                if (ez_net_cnf_get_combination((L_c8 *)D_003F4400, k)->f0 >= 0) {
                    menu->config_index = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC490[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else if (input == 1) {
            s32 found = 0;
            s32 i;

            func_L00_007647B0(0);
            for (i = 1; i < 5; i++) {
                s32 k = menu->config_index - i;

                if (k <= 0) {
                    k += 4;
                }
                if (ez_net_cnf_get_combination((L_c8 *)D_003F4400, k)->f0 >= 0) {
                    menu->config_index = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC490[0]));
                menu->state = 0xB;
                menu->confirm_state = 0;
                menu->alternate_confirm_state = 3;
                menu->cancel_state = 0xD;
            }
        } else if (D_00220FF4 != 0 || input == 7) {
            menu->message[0] = 0;
            menu->f270 = 0;
            func_L00_007647B0(0x64);
            menu->state = 5;
        } else if (input == 5) {
            func_L00_007647B0(0x16);
            menu->state = 0xD;
            menu_state->f118 = 0x2A;
        } else if (input == 8) {
            func_L00_007647B0(0x65);
            mp_entry_alt(menu);
        }
        break;
    case 5: {
        E_c8 *e = ez_net_cnf_get_combination((L_c8 *)D_003F4400, menu->config_index);

        if (e != 0) {
            libc_strncpy(menu->f1210, e->f88, 0x31);
            menu->f1210[0x32] = 0;
        }
        if (func_01E9A360(config_name, e->f8, (s32)D_003F4C00) < 0) {
            libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC4A0[0]));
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
            func_00126E20(0);
            if (ez_net_ctl_set_properties((s32)D_003F4C00) == -1) {
                libc_sprintf((s8 *)menu->message, (s8 *)func_L00_005C9F50(D_004BC4A4[0]), menu->f1210);
                menu->state = 0xB;
                menu->confirm_state = 1;
                menu->alternate_confirm_state = 0;
                menu->cancel_state = 0xD;
            } else {
                func_01E9A738();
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

        menu->items[9]->vt->fE8(menu->items[9], func_L00_005C9F50(0x2EB1));
        elapsed = mp_milliseconds(menu) - menu->start_time;
        ez_net_ctl_get_status(&menu->f1264, (s32)menu->message, 0x100);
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
        if (menu->f1264.f28 == 4) {
            if (menu->f1264.f2C == 0) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1285));
            } else if (menu->f1264.f2C == -0x12E) {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1281));
            } else {
                libc_strcpy(menu->message, (char *)func_L00_005C9F50(0x1281));
            }
        }
        if (menu->f1264.f30 == 3) {
            menu->state = 0xC;
        } else if (menu->f1264.f30 == 5) {
            menu->state = 9;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 7;
            menu->cancel_state = 0xD;
            menu->f13A8 = 0;
        } else if (elapsed > 0xEA60) {
            libc_strcpy(menu->message, (char *)func_L00_005C9F50(D_004BC4A8[0]));
            menu->state = 9;
            menu->confirm_state = 0;
            menu->alternate_confirm_state = 7;
            menu->cancel_state = 0xD;
            menu->f13A8 = 1;
        }
        if (input == 5) {
            func_L00_007647B0(0x66);
            menu->state = 9;
            menu->confirm_state = 0xD;
        }
        break;
    }
    case 9:
        func_L00_00733B68(menu);
        menu->state = 0xA;
        break;
    case 10: {
        ez_net_ctl_get_status(&menu->f1264, (s32)buf, 0x100);
        if (menu->confirm_state == 0xD) {
            menu->state = 0xD;
        } else if (menu->f1264.f30 == 5 || func_L00_00733BA8(menu) > 0xEA60) {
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
            func_L00_007647B0(0x67);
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
    menu->items[9]->vt->fE8(menu->items[9], func_L00_005C9F50(0x23C1));
    menu->items[9]->vt->f24(menu->items[9], 1, 0);
    menu->items[8]->vt->fE8(menu->items[8], func_L00_005C9F50(0x23C6));
    menu->items[8]->vt->f24(menu->items[8], 1, 0);
    menu->items[7]->vt->fE8(menu->items[7], func_L00_005C9F50(0x12C1));
    menu->items[7]->vt->f24(menu->items[7], 1, 0);

    switch (menu->state) {
    case 1:
        menu->items[0]->vt->fE8(menu->items[0], func_L00_005C9F50(0x12C0));
        break;
    case 2:
    case 3:
        menu->items[0]->vt->fE8(menu->items[0], func_L00_005C9F50(0x1193));
        break;
    case 4: {
        s32 i;

        menu->items[0]->vt->fE8(menu->items[0], func_L00_005C9F50(0x1194));
        menu->items[9]->vt->f24(menu->items[9], 2, 0);
        menu->items[8]->vt->f24(menu->items[8], 2, 0);
        menu->items[7]->vt->f24(menu->items[7], 2, 0);
        for (i = 0; i < 4; i++) {
            s32 k = i + 1;
            E_c8 *e;

            e = ez_net_cnf_get_combination((L_c8 *)D_003F4400, k);
            if (e->f0 >= 0) {
                s32 len;
                s32 cut;
                f32 width;

                libc_memset(buf, 0, 0x50);
                len = libc_strlen((u8 *)e->f48);
                width = menu->items[k]->vt->f120(menu->items[k]);
                cut = text_fit_length((s32)e->f48, menu->items[k]->vt->f11C(menu->items[k], menu->gui_id_base), (s32)D_00221008, width);
                libc_strncpy((char *)buf, e->f48, cut);
                if (cut < len) {
                    func_0011A5D0(buf, (u8 *)D_00221010);
                }
                menu->items[k]->vt->f28(menu->items[k], (s32)buf);
                menu->items[k]->vt->f24(menu->items[k], 4, 0);
            } else {
                menu->items[k]->vt->f28(menu->items[k], func_L00_005C9F50(0x2EB0));
                menu->items[k]->vt->f24(menu->items[k], 3, 0);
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
        menu->items[0]->vt->fE8(menu->items[0], (s32)menu->message);
        if (menu->state == 8) {
            menu->items[9]->vt->fE8(menu->items[9], func_L00_005C9F50(0xCD5));
            menu->items[9]->vt->f24(menu->items[9], 2, 0);
        }
        break;
    case 11:
        func_L00_0069D028(menu->gui_id_base | 0x2C, 1);
        menu->items[0]->vt->fE8(menu->items[0], func_L00_005C9F50(D_004BC4B4[0]));
        menu->items[0]->vt->f10C(menu->items[0], D_00221018);
        menu->items[0]->vt->f10C(menu->items[0], menu->message);
        menu->items[9]->vt->fE8(menu->items[9], func_L00_005C9F50(0x2EB1));
        menu->items[9]->vt->f24(menu->items[9], 2, 0);
        menu->items[8]->vt->fE8(menu->items[8], func_L00_005C9F50(0x125D));
        menu->items[8]->vt->f24(menu->items[8], 2, 0);
        menu->items[7]->vt->f24(menu->items[7], 2, 0);
        menu->items[1]->vt->f28(menu->items[1], func_L00_005C9F50(0x2EB0));
        menu->items[1]->vt->f24(menu->items[1], 3, 0);
        menu->items[2]->vt->f28(menu->items[2], func_L00_005C9F50(0x2EB0));
        menu->items[2]->vt->f24(menu->items[2], 3, 0);
        menu->items[3]->vt->f28(menu->items[3], func_L00_005C9F50(0x2EB0));
        menu->items[3]->vt->f24(menu->items[3], 3, 0);
        menu->items[4]->vt->f28(menu->items[4], func_L00_005C9F50(0x2EB0));
        menu->items[4]->vt->f24(menu->items[4], 3, 0);
        break;
    case 12:
    case 13:
        break;
    }

    if (menu->state == 0xD) {
        menu->state = 1;
        menu_state->f118 = 0x2A;
    } else if (menu->state == 0xC) {
        func_L00_007647B0(0x17);
        menu_state->f118 = 0xD;
    }
    if (menu->config_index > 0) {
        E_c8 *e;

        mp_screen_set_selection((Type0 *)menu, menu->config_index, 0);
        e = ez_net_cnf_get_combination((L_c8 *)D_003F4400, menu->config_index);
        if (e != 0) {
            menu->items[5]->vt->fE8(menu->items[5], (s32)e->f88);
        }
    } else {
        mp_screen_set_selection((Type0 *)menu, -1, 0);
    }
    if (menu->focused_item != -1) {
        func_L00_0071BA48((Type0 *)menu, menu->items[menu->focused_item]->vt->f44(menu->items[menu->focused_item]));
    } else {
        func_L00_0071BA48((Type0 *)menu, -1);
    }
    return 1;
}
