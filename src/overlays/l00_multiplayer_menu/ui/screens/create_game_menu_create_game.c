#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetMethods {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    void (*notify_state)(Widget *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*get_id_base)(Widget *);
    u8 pad48[0x8C - 0x48];
    s32 (*get_visible_rows)(Widget *);
    s32 (*get_first_visible)(Widget *);
    s32 (*get_item_count)(Widget *);
    u8 pad98[0xA4 - 0x98];
    void (*set_selected)(Widget *, s32);
    s32 (*get_selected)(Widget *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*selection_changed)(Widget *);
    u8 padC4[0xD4 - 0xC4];
    void (*set_value)(Widget *, s32);
    s32 (*get_value)(Widget *);
    s32 (*value_changed)(Widget *);
    u8 padE0[0xE8 - 0xE0];
    void (*set_text)(Widget *, char *);
    u8 padEC[0x11C - 0xEC];
    s32 (*get_pixel_size)(Widget *, s32);
    f32 (*get_scale)(Widget *);
} WidgetMethods;

struct Widget {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x18 - 8];
    char name[0x40];
    WidgetMethods *vt;
    u8 pad5C[0x128 - 0x5C];
    s32 x128;
    u8 pad12C[0x49C - 0x12C];
    u8 x49C;
    u8 x49D;
};

typedef struct CreateGameMenu {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    Widget *xB0[2];
    Widget *xB8;
    Widget *mode_selector;
    Widget *xC0;
    Widget *xC4;
    Widget *xC8;
    Widget *xCC;
    Widget *xD0;
    Widget *xD4;
    Widget *xD8;
    Widget *xDC;
    Widget *xE0;
    Widget *xE4;
    Widget *xE8;
    Widget *xEC;
    Widget *xF0;
    Widget *xF4;
    Widget *xF8;
    Widget *xFC;
    Widget *x100;
    Widget *x104;
    Widget *x108;
    Widget *x10C;
    Widget *x110;
    Widget *x114;
    Widget *x118;
    Widget *x11C;
    Widget *x120;
    Widget *x124;
    Widget *x128;
    Widget *x12C;
    Widget *x130;
    Widget *x134;
    Widget *x138;
    Widget *x13C;
    Widget *x140;
    Widget *x144;
    Widget *x148;
    Widget *x14C;
    Widget *x150;
    Widget *x154;
    Widget *x158;
    Widget *x15C;
    Widget *x160;
    Widget *x164;
    Widget *x168;
    Widget *x16C;
    Widget *x170;
    Widget *x174;
    Widget *x178;
    Widget *x17C;
    Widget *x180;
    Widget *x184;
    Widget *x188;
    Widget *x18C;
    Widget *x190;
    Widget *x194;
    Widget *x198;
    Widget *x19C;
    Widget *x1A0;
    Widget *x1A4;
    Widget *x1A8;
    Widget *x1AC;
    Widget *x1B0;
    Widget *x1B4;
    Widget *x1B8;
    Widget *x1BC;
    Widget *x1C0;
    Widget *x1C4;
    Widget *x1C8;
    Widget *x1CC;
    Widget *x1D0;
    Widget *x1D4;
    Widget *x1D8;
    Widget *x1DC;
    Widget *x1E0;
    Widget *x1E4;
    Widget *x1E8;
    Widget *x1EC;
    Widget *x1F0;
    Widget *x1F4;
    Widget *x1F8;
    Widget *x1FC;
    Widget *x200;
    Widget *x204;
    Widget *x208;
    Widget *x20C;
    Widget *x210;
    Widget *x214;
    Widget *x218;
    Widget *x21C;
    Widget *x220;
    Widget *x224;
    Widget *x228;
    Widget *x22C;
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    char x260[0x40];
    u8 x2A0;
    u8 pad2A1[0x708 - 0x2A1];
    s32 x708;
    s32 x70C[10];
    u8 x734[0x14];
    u8 x748[4];
    u8 x74C;
} CreateGameMenu;

typedef struct NetGameSettings {
    s8 x00;
    s8 x01;
    s8 x02;
    s8 x03;
    s8 x04;
    s8 x05;
    s8 x06;
    s8 x07;
    s8 x08;
    s8 x09;
    s8 x0A;
    s8 x0B;
    s8 x0C;
    s8 x0D;
    s8 x0E;
    s8 x0F;
    s8 x10;
    s8 x11;
    s8 x12;
    s8 x13;
    s8 x14;
    s8 x15;
    s8 x16;
    s8 x17;
    s8 x18;
    u8 x19;
    u8 x1A;
    u8 x1B;
    s8 x1C;
    s8 x1D;
    s8 x1E;
    s8 x1F;
    s8 x20;
    s8 x21;
    s8 x22;
    s8 x23;
    s8 x24;
    s8 x25;
    u8 x26;
    s8 x27;
    s8 x28;
    u8 x29;
    s8 x2A;
    s8 x2B;
    u8 x2C;
    s8 x2D;
    u8 x2E;
    s8 x2F;
    s8 x30;
    s8 x31;
    s8 x32;
    s8 x33;
    s8 x34;
    s8 x35;
    s8 x36;
    s8 x37;
    s8 x38;
    s8 x39;
    s8 x3A;
    u8 pad3B;
    s32 x3C;
} NetGameSettings;

typedef struct Player {
    s32 id;
} Player;

typedef struct Session {
    u8 pad0[0x34];
    Player *player;
    u8 pad38[4];
    Player *host;
} Session;

typedef struct Global {
    u8 pad000[0x38];
    s32 x38;
    u8 pad03C[0xB8 - 0x3C];
    u8 xB8;
    u8 pad0B9[0x1DC - 0xB9];
    char x1DC[0x20];
} Global;

typedef struct Attributes {
    s32 values[0x46];
    s32 rest[0xD2];
    void *vtable;
} Attributes;

typedef struct CreateGameRequest {
    char name[0x10];
    char text[0x130];
    u8 password[0x20];
    s32 time;
    s32 x164;
    s32 x168;
    s32 x16C;
    s32 x170;
    s32 x174;
    s32 x178;
    s32 x17C;
    s32 x180;
    s32 x184;
    s32 x188;
    s32 x18C;
    s32 x190;
    s32 x194;
} CreateGameRequest;

extern Global online_session_state;
extern NetGameSettings net_game_settings;
extern u8 D_00220A60;
extern void *mp_menu_manager;
extern const char create_game_session_hex_format[];
extern Session *mp_session;

extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_00146D10(void);
extern void net_game_settings_apply_preset(s32);
extern s32 text_get(s32);
extern s32 mp_game_host_with_dialogs(CreateGameRequest *);
extern void mp_game_settings_construct(Attributes *);
extern void mp_game_settings_destructor(Attributes *, s32);
extern s32 mp_game_setting_index(s32);
extern void mp_game_setting_value_set(Attributes *, s32, s32);
extern void mp_game_settings_pack_all(Attributes *, CreateGameRequest *);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0072D110(CreateGameMenu *, s32);
extern s32 mp_map_level_by_index(s32);
extern s32 mp_eight_toggle_screen_option_count(void);
extern s32 mp_eight_toggle_screen_flag_index(s32);
extern s32 *func_L00_00764E48(s32);

/* Stores one attribute of the game that is about to be announced. */
static inline void set_attribute(Attributes *attributes, s32 id, s32 value) {
    mp_game_setting_value_set(attributes, mp_game_setting_index(id), value);
}

/* Sets how many players the game takes and how many it has. */
static inline void set_places(CreateGameRequest *request, s32 most, s32 now) {
    request->x164 = most;
    request->x168 = now;
}

/* Whether a weapon or vehicle is allowed in the game. */
static inline s32 is_allowed(CreateGameMenu *self, s32 index) {
    s32 allowed = 0;

    if (func_L00_0072D110(self, index)) {
        allowed = 1;
    }
    return allowed;
}

/* Copies the choices of the set-up page into the game's rules, announces the game with them and returns whether it was created. */
s32 create_game_menu_create_game(CreateGameMenu *self) {
    u8 open[4];
    Attributes attributes;
    CreateGameRequest request;
    void *context = mp_menu_manager;
    Player *player = mp_session->player;
    s32 mode = 2;
    s32 map;
    s32 *slots;
    s32 any;
    s32 bits;
    s32 result;
    s32 private;
    s32 choice;
    s32 kind;
    s32 from;
    s32 i;
    s32 other;
    s32 weapon;
    s32 end;

    if (self->mode_selector->vt->get_selected(self->mode_selector) == 0) {
        net_game_settings_apply_preset(0);
        mode = 0;
        net_game_settings.x29 = self->xE4->vt->get_value(self->xE4);
        net_game_settings.x1B = self->xE8->vt->get_value(self->xE8) / 10;
        net_game_settings.x26 = self->xEC->vt->get_value(self->xEC);
        net_game_settings.x24 = self->xF0->vt->get_value(self->xF0);
        net_game_settings.x2A = self->xF4->vt->get_selected(self->xF4) != 1;
        net_game_settings.x16 = self->xF8->vt->get_selected(self->xF8) != 0;
        net_game_settings.x23 = self->xF8->vt->get_selected(self->xF8) == 1;
        net_game_settings.x0A = self->xF8->vt->get_selected(self->xF8) == 2;
        net_game_settings.x18 = 0;
    } else if (self->mode_selector->vt->get_selected(self->mode_selector) == 1) {
        net_game_settings_apply_preset(3);
        mode = 3;
        net_game_settings.x1D = self->x118->vt->get_value(self->x118) / 30;
        net_game_settings.x2C = self->x11C->vt->get_value(self->x11C);
        net_game_settings.x22 = self->x120->vt->get_selected(self->x120);
        net_game_settings.x2D = self->x124->vt->get_selected(self->x124);
        net_game_settings.x2E = self->x128->vt->get_value(self->x128);
        net_game_settings.x18 = self->xC8->vt->get_value(self->xC8);
    } else if (self->mode_selector->vt->get_selected(self->mode_selector) == 2) {
        net_game_settings_apply_preset(4);
        net_game_settings.x19 = self->x12C->vt->get_value(self->x12C);
        net_game_settings.x18 = self->xC8->vt->get_value(self->xC8);
        switch (self->x130->vt->get_selected(self->x130)) {
        case 0:
            net_game_settings.x34 = 0;
            net_game_settings.x35 = 0;
            break;
        case 1:
            net_game_settings.x34 = 1;
            net_game_settings.x35 = 1;
            break;
        case 2:
            net_game_settings.x35 = 0;
            net_game_settings.x34 = 1;
            break;
        }
        switch (self->x134->vt->get_selected(self->x134)) {
        case 0:
            net_game_settings.x33 = 0;
            break;
        case 1:
            net_game_settings.x33 = 2;
            break;
        case 2:
            net_game_settings.x33 = 4;
            break;
        case 3:
            net_game_settings.x33 = 6;
            break;
        }
        mode = 4;
    } else if (self->mode_selector->vt->get_selected(self->mode_selector) == 3) {
        net_game_settings_apply_preset(1);
        mode = 1;
        net_game_settings.x1A = self->x108->vt->get_value(self->x108);
        net_game_settings.x37 = self->x10C->vt->get_selected(self->x10C) == 0;
        net_game_settings.x39 = self->x110->vt->get_selected(self->x110);
        net_game_settings.x3A = self->x114->vt->get_selected(self->x114);
        net_game_settings.x18 = self->xC8->vt->get_value(self->xC8);
    } else if (self->mode_selector->vt->get_selected(self->mode_selector) == 4) {
        net_game_settings_apply_preset(2);
        choice = self->x100->vt->get_selected(self->x100);
        if (choice == 1) {
            net_game_settings.x1E = 1;
            net_game_settings.x19 = 0;
            net_game_settings.x24 = -1;
        } else {
            net_game_settings.x19 = self->xFC->vt->get_value(self->xFC);
            net_game_settings.x1E = 0;
            net_game_settings.x24 = 6;
        }
        mode = 2;
        net_game_settings.x22 = self->x104->vt->get_selected(self->x104);
        net_game_settings.x18 = self->xC8->vt->get_value(self->xC8);
    }
    map = mp_map_level_by_index(self->xC0->vt->get_selected(self->xC0));
    kind = self->xCC->vt->get_selected(self->xCC);
    if (kind == 0) {
        net_game_settings.x31 = 0;
    } else if (kind == 1) {
        net_game_settings.x31 = 1;
    } else if (kind == 2) {
        net_game_settings.x31 = 2;
    }
    net_game_settings.x2F = self->xD4->vt->get_selected(self->xD4) != 0;
    net_game_settings.x30 = self->xD4->vt->get_selected(self->xD4) == 2;
    net_game_settings.x1F = self->xD8->vt->get_selected(self->xD8) == 1;
    net_game_settings.x21 = self->xDC->vt->get_selected(self->xDC) != 0;
    net_game_settings.x20 = self->xE0->vt->get_selected(self->xE0) != 0;
    slots = func_L00_00764E48(self->xC0->vt->get_selected(self->xC0));
    for (from = 0; from < 4; from++) {
        open[from] = self->x748[from];
    }
    for (i = 0; i < 4; i++) {
        if (slots[i] == 0 || self->xD0->vt->get_selected(self->xD0) == 0) {
            open[i] = 0;
        }
    }
    any = 0;
    for (other = 0; other < 4; other++) {
        if (open[other] == 1) {
            any = 1;
        }
    }
    net_game_settings.x0D = any;
    net_game_settings.x02 = open[0];
    net_game_settings.x00 = open[1];
    net_game_settings.x01 = open[2];
    net_game_settings.x03 = open[3];
    net_game_settings.x04 = self->xD0->vt->get_selected(self->xD0);
    net_game_settings.x05 = self->xD0->vt->get_selected(self->xD0);
    bits = 0x46002;
    if (self->xD8->vt->get_selected(self->xD8) != 2) {
        bits = 0x66002;
    }
    for (weapon = 0; weapon < mp_eight_toggle_screen_option_count(); weapon++) {
        s32 bit = mp_eight_toggle_screen_flag_index(weapon);

        bits |= self->x734[bit] << bit;
    }
    net_game_settings.x3C = bits;
    mp_game_settings_construct(&attributes);
    set_attribute(&attributes, 0x01, 0);
    set_attribute(&attributes, 0x02, 10);
    set_attribute(&attributes, 0x03, map);
    set_attribute(&attributes, 0x04, 0);
    set_attribute(&attributes, 0x05, mode);
    set_attribute(&attributes, 0x08, 0);
    set_attribute(&attributes, 0x09, 0);
    set_attribute(&attributes, 0x0A, 0);
    set_attribute(&attributes, 0x0B, net_game_settings.x00);
    set_attribute(&attributes, 0x0C, net_game_settings.x01);
    set_attribute(&attributes, 0x0D, net_game_settings.x02);
    set_attribute(&attributes, 0x0E, net_game_settings.x03);
    set_attribute(&attributes, 0x0F, net_game_settings.x04);
    set_attribute(&attributes, 0x10, net_game_settings.x05);
    set_attribute(&attributes, 0x11, is_allowed(self, 1));
    set_attribute(&attributes, 0x12, is_allowed(self, 2));
    set_attribute(&attributes, 0x13, is_allowed(self, 3));
    set_attribute(&attributes, 0x14, is_allowed(self, 4));
    set_attribute(&attributes, 0x15, is_allowed(self, 5));
    set_attribute(&attributes, 0x16, is_allowed(self, 6));
    set_attribute(&attributes, 0x17, is_allowed(self, 7));
    set_attribute(&attributes, 0x18, is_allowed(self, 8));
    set_attribute(&attributes, 0x19, is_allowed(self, 11));
    set_attribute(&attributes, 0x1A, is_allowed(self, 12));
    set_attribute(&attributes, 0x1B, is_allowed(self, 13));
    set_attribute(&attributes, 0x1C, is_allowed(self, 14));
    set_attribute(&attributes, 0x1D, is_allowed(self, 15));
    set_attribute(&attributes, 0x1F, is_allowed(self, 16));
    set_attribute(&attributes, 0x20, is_allowed(self, 17));
    set_attribute(&attributes, 0x21, is_allowed(self, 18));
    set_attribute(&attributes, 0x22, is_allowed(self, 19));
    set_attribute(&attributes, 0x24, net_game_settings.x06);
    set_attribute(&attributes, 0x25, net_game_settings.x07);
    set_attribute(&attributes, 0x26, net_game_settings.x08);
    set_attribute(&attributes, 0x27, net_game_settings.x09);
    set_attribute(&attributes, 0x28, net_game_settings.x0B);
    set_attribute(&attributes, 0x29, net_game_settings.x0C);
    set_attribute(&attributes, 0x2A, net_game_settings.x0D);
    set_attribute(&attributes, 0x2B, net_game_settings.x27);
    set_attribute(&attributes, 0x2C, net_game_settings.x0F);
    set_attribute(&attributes, 0x2D, net_game_settings.x10);
    set_attribute(&attributes, 0x2E, net_game_settings.x11);
    set_attribute(&attributes, 0x2F, net_game_settings.x12);
    set_attribute(&attributes, 0x30, net_game_settings.x13);
    set_attribute(&attributes, 0x31, net_game_settings.x16);
    set_attribute(&attributes, 0x32, net_game_settings.x1E);
    set_attribute(&attributes, 0x33, net_game_settings.x1F);
    set_attribute(&attributes, 0x34, net_game_settings.x20);
    set_attribute(&attributes, 0x35, net_game_settings.x21);
    set_attribute(&attributes, 0x36, net_game_settings.x22);
    set_attribute(&attributes, 0x37, net_game_settings.x23);
    set_attribute(&attributes, 0x38, net_game_settings.x28);
    set_attribute(&attributes, 0x39, net_game_settings.x2D);
    set_attribute(&attributes, 0x3B, net_game_settings.x2F);
    set_attribute(&attributes, 0x3C, net_game_settings.x30);
    set_attribute(&attributes, 0x3D, net_game_settings.x2A);
    set_attribute(&attributes, 0x3E, net_game_settings.x3A);
    set_attribute(&attributes, 0x42, net_game_settings.x31);
    set_attribute(&attributes, 0x43, (u32)net_game_settings.x18 / 5);
    if (mode == 0) {
        set_attribute(&attributes, 8, net_game_settings.x1B * 10);
        set_attribute(&attributes, 9, net_game_settings.x26);
        set_attribute(&attributes, 10, (u8)net_game_settings.x24);
        if (net_game_settings.x29 == 5) {
            set_attribute(&attributes, 0x40, 0);
        } else if (net_game_settings.x29 == 10) {
            set_attribute(&attributes, 0x40, 1);
        } else {
            set_attribute(&attributes, 0x40, 2);
        }
    } else if (mode == 3) {
        set_attribute(&attributes, 8, net_game_settings.x1D * 30);
        set_attribute(&attributes, 9, net_game_settings.x2C);
        set_attribute(&attributes, 10, net_game_settings.x2E);
    } else if (mode == 4) {
        set_attribute(&attributes, 8, net_game_settings.x19);
        set_attribute(&attributes, 9, net_game_settings.x33);
        set_attribute(&attributes, 0x3F, self->x130->vt->get_selected(self->x130));
    } else if (mode == 1) {
        set_attribute(&attributes, 8, net_game_settings.x1A);
        set_attribute(&attributes, 9, net_game_settings.x37);
        set_attribute(&attributes, 10, net_game_settings.x39);
    } else if (mode == 2) {
        set_attribute(&attributes, 8, net_game_settings.x19);
        set_attribute(&attributes, 9, net_game_settings.x2F);
        set_attribute(&attributes, 10, net_game_settings.x22);
    }
    if (D_00220A60 != 0) {
        online_session_state.xB8 = 1;
        set_attribute(&attributes, 0x3A, 1);
        set_attribute(&attributes, 0x45, mp_session->host->id);
    } else {
        online_session_state.xB8 = 0;
        set_attribute(&attributes, 0x3A, 0);
        set_attribute(&attributes, 0x45, player->id);
    }
    request.time = func_00146D10();
    set_places(&request, 10, 1);
    request.x16C = 0;
    request.x170 = 0;
    request.x174 = 0;
    request.x178 = 0;
    request.x17C = 0;
    request.x180 = 0;
    request.x184 = 0;
    request.x188 = 0;
    request.x18C = 0;
    request.x190 = 0;
    request.x194 = 0;
    request.name[0] = 0;
    request.password[0] = 0;
    libc_strcpy(request.name, self->x260);
    for (end = libc_strlen(request.name) + 1; end < 16; end++) {
        request.name[end] = ' ';
    }
    libc_sprintf(request.text, create_game_session_hex_format, online_session_state.x38);
    result = 1;
    private = self->xC4->vt->get_selected(self->xC4) == 1;
    if (self->x2A0 != 0) {
        if (request.password[0] != 0) {
            private = 1;
            libc_strcpy((char *)request.password, online_session_state.x1DC);
        }
    } else {
        request.password[0] = 0;
        if (private) {
            s32 done;

            do {
                done = 1;
                if (mp_menu_show_text_entry(context, (char *)text_get(0xF5D), (char *)request.password, 0, 14, 0, 0, 0, 1) == 2 ||
                    libc_strlen((char *)request.password) == 0) {
                    s32 title = text_get(0x351C);

                    if (mp_menu_show_message_box(context, title, text_get(0x1B9E), 0x14, 0, 0, 0, 0.6f) == 4) {
                        done = 0;
                    } else {
                        result = 0;
                    }
                }
            } while (!done);
        }
    }
    set_attribute(&attributes, 0x41, (s8)private);
    mp_game_settings_pack_all(&attributes, &request);
    if (result) {
        result = mp_game_host_with_dialogs(&request);
    }
    mp_game_settings_destructor(&attributes, 2);
    return result;
}
