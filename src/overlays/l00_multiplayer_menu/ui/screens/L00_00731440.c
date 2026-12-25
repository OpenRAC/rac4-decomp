/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct VObj VObj;
typedef struct {
    u8 _p0[0x20];
    void (*f20)(VObj *, s32, s32);
    u8 _p24[0x88 - 0x24];
    void (*f88)(VObj *, s32);
    s32 (*f8C)(VObj *);
    s32 (*f90)(VObj *);
    s32 (*f94)(VObj *);
    u8 _p98[0xE8 - 0x98];
    void (*fE8)(VObj *, s32);
    u8 _pEC[0x10C - 0xEC];
    void (*f10C)(VObj *, u8 *);
    u8 _p110[0x124 - 0x110];
    s32 (*f124)(VObj *);
    s32 (*f128)(VObj *);
} VT;
struct VObj {
    u8 _p0[0x58];
    VT *vt;
};

typedef struct {
    u8 _p0[0xB0];
    VObj *items[7];
    u8 _pCC[0x240 - 0xCC];
    s32 f240;
} Screen;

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
    void *f9C;
    u8 _pA0[0xE0 - 0xA0];
    Login *fE0;
    u8 _pE4[0x118 - 0xE4];
    s32 f118;
} Ctx;

extern Ctx *mp_menu_manager;
extern u8 D_00211F48[];
extern Request D_0021DB80;
extern s32 D_0021DB90;
extern u8 D_00220FDC;
extern u8 D_00220FE8[];
extern s32 D_002233C8;
extern Status D_002233D0;
extern Status D_002233E0;
extern s32 D_002233F0;
extern s32 D_002233F4;
extern char *D_002233F8;
extern u16 D_002233FC;
extern u8 D_003CED70[];
extern u8 D_003F4260[];
extern u8 D_004D96E8[];

extern s32 func_0011A2DC(void *, void *, s32);
extern void *libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern s32 dnas_init(Setup *, s32, s32, s32, s32 *);
extern s32 dnas_auth(Request *);
extern s32 dnas_shutdown(void);
extern s32 dnas_abort(void);
extern s32 func_L00_004EFD28(Status *);
extern s32 dnas_proxy(s32, char *, u16);
extern s32 func_L00_004EFE20(s32 *, u8 *, s32, u16 *);
extern void func_L00_007322A0(Screen *, Status *, u8 *);
extern s32 func_L00_00733B68(void *);
extern s32 func_L00_00733BA8(void *);
extern void func_L00_007647B0(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);

u8 D_00220FD0[8] = {0x27, 0xFE, 0x2D, 0xBF, 0xC2, 0xAF, 0x29, 0x3A};
s32 D_00220FD8 = 60;

/* Starts the check, with the time limit only if there is one. */
static __inline__ s32 start_check(Setup *setup, s32 *limits) {
    if (D_00220FD8 > 0) {
        return dnas_init(setup, 0x30, 0, 0, limits);
    }
    return dnas_init(setup, 0x30, 0, 0, NULL);
}

/* Steps the sign-on check at D_002233C8 (start, proxy, request, wait, error, close, done) with the message msg, shows
 * the texts and widgets of the new state, and names the next screen once the check is over. */
s32 func_L00_00731440(Screen *s, s32 msg) {
    switch (D_002233C8) {
    case 0: {
        s32 result;

        {
            Setup setup;
            s32 limits[2];

            libc_memset(&D_002233D0, 0, sizeof(Status));
            libc_memset(&D_002233E0, 0, sizeof(Status));
            libc_memset(&setup, 0, sizeof(Setup));
            setup.f0 = 1;
            setup.fC = D_004D96E8;
            setup.f10 = 0x10000;
            setup.f4 = D_00220FD0;
            setup.f8 = 8;
            if (D_00220FD8 > 0) {
                libc_memset(limits, 0, sizeof(limits));
                limits[0] = D_00220FD8;
                limits[1] = 0x20;
            }
            result = start_check(&setup, limits);
            if (result < 0) {
                func_L00_007647B0(0x62);
                D_002233C8 = 8;
                D_002233F0 = result;
                D_002233F4 = 0;
                dnas_shutdown();
            } else if (D_00220FDC != 0) {
                D_002233C8 = 1;
            } else {
                D_002233C8 = 2;
            }
            s->items[5]->vt->f20(s->items[5], 1, 0);
        }
        break;
    }
    case 1: {
        u8 name[0x100];
        u16 port;
        s32 mode;
        s32 result;

        result = dnas_proxy(1, D_002233F8, D_002233FC);
        if (result < 0) {
            func_L00_007647B0(0x62);
            D_002233C8 = 8;
            D_002233F4 = 1;
            D_002233F0 = result;
        } else {
            func_L00_004EFE20(&mode, name, sizeof(name), &port);
            D_002233C8 = 2;
        }
        break;
    }
    case 2: {
        s32 result;

        D_0021DB80.magic = 0x3C3360AB;
        D_0021DB80.f4 = D_00211F48;
        D_0021DB80.f8 = &D_0021DB90;
        D_0021DB90 = 0;
        result = dnas_auth(&D_0021DB80);
        if (result < 0) {
            func_L00_007647B0(0x62);
            D_002233C8 = 8;
            D_002233F4 = 2;
            D_002233F0 = result;
        } else {
            D_002233C8 = 3;
        }
        break;
    }
    case 3: {
        s32 error;
        s32 result = func_L00_004EFD28(&D_002233D0);

        if (result < 0) {
            func_L00_007647B0(0x62);
            D_002233C8 = 8;
            D_002233F4 = 2;
            D_002233F0 = result;
            break;
        }
        if (func_0011A2DC(&D_002233E0, &D_002233D0, sizeof(Status)) != 0) {
            s32 type = D_002233D0.type;

            if (type == 5) {
                D_002233C8 = 9;
                dnas_shutdown();
            } else if (type == 6 || type == 7) {
                func_L00_007647B0(0x62);
                D_002233C8 = 4;
                D_002233F4 = 2;
                func_L00_007322A0(s, &D_002233D0, D_003F4260);
            }
        }
        D_002233E0 = D_002233D0;
        if (D_002233C8 == 3 && msg == 5) {
            func_L00_007647B0(0x60);
            error = dnas_abort();
            if (error < 0) {
                func_L00_007647B0(0x62);
                D_002233C8 = 8;
                D_002233F4 = 2;
                D_002233F0 = error;
            }
            D_002233C8 = 5;
        }
        break;
    }
    case 5: {
        s32 result = func_L00_004EFD28(&D_002233D0);

        if (result < 0) {
            func_L00_007647B0(0x62);
            D_002233C8 = 8;
            D_002233F4 = 2;
            D_002233F0 = result;
            break;
        }
        if (func_0011A2DC(&D_002233E0, &D_002233D0, sizeof(Status)) != 0) {
            s32 type = D_002233D0.type;

            if (type == 5) {
                D_002233C8 = 9;
                dnas_shutdown();
            } else if (type == 6 || type == 7) {
                D_002233C8 = 4;
                D_002233F4 = 2;
                func_L00_007322A0(s, &D_002233D0, D_003F4260);
            } else if (type == 2) {
                D_002233C8 = 6;
                D_002233F4 = 10;
                dnas_shutdown();
            }
        }
        break;
    }
    case 8: {
        s32 result = D_002233F0;

        if (result >= -0x194 && result < -0x190) {
            D_002233C8 = 4;
            D_002233F4 = 2;
            D_002233D0.type = 6;
            D_002233D0.code = result;
            func_L00_007322A0(s, &D_002233D0, D_003F4260);
        } else {
            D_002233C8 = 4;
            D_002233F4 = 4;
            libc_strcpy(D_003F4260, text_get(0x11B1));
            libc_strcpy(D_003F4260 + 0x50, text_get(0x11B1));
            libc_strcpy(D_003F4260 + 0xF0, text_get(0x11B1));
        }
        break;
    }
    case 4:
        if (msg == 1 || msg == 14) {
            if (s->items[1]->vt->f124(s->items[1]) == 0) {
                func_L00_007647B0(0x63);
            }
            s->items[1]->vt->f88(s->items[1], s->items[1]->vt->f90(s->items[1]) - 1);
            return 1;
        } else if (msg == 2 || msg == 15) {
            if (s->items[1]->vt->f128(s->items[1]) == 0) {
                func_L00_007647B0(0x63);
            }
            s->items[1]->vt->f88(s->items[1], s->items[1]->vt->f90(s->items[1]) + 1);
            return 1;
        } else if (msg == 7) {
            func_L00_007647B0(0x61);
            D_002233C8 = D_002233F4;
        } else if (msg == 5) {
            func_L00_007647B0(0x60);
            D_002233C8 = 6;
            D_002233F4 = 11;
            dnas_shutdown();
        }
        break;
    case 6:
        func_L00_00733B68(mp_menu_manager->f9C);
        D_002233C8 = 7;
        break;
    case 7: {
        s32 state[16];
        void *timer = mp_menu_manager->f9C;

        ez_net_ctl_get_status(state, D_003CED70, 0x40);
        if (state[12] == 5) {
            D_002233C8 = D_002233F4;
        } else if (func_L00_00733BA8(timer) > 0xEA60) {
            D_002233C8 = D_002233F4;
        }
        break;
    }
    case 9:
        D_002233C8 = 12;
        break;
    case 10:
    case 11:
    case 12:
        break;
    }

    switch (D_002233C8) {
    case 0:
    case 1:
    case 2:
        s->items[0]->vt->f20(s->items[0], 2, 0);
        s->items[1]->vt->fE8(s->items[1], text_get(0x11AD));
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 2, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 1, 0);
        s->items[6]->vt->f20(s->items[6], 1, 0);
        break;
    case 3:
        s->items[0]->vt->f20(s->items[0], 2, 0);
        s->items[1]->vt->fE8(s->items[1], text_get(0x11AD));
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 2, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 1, 0);
        s->items[6]->vt->f20(s->items[6], 2, 0);
        break;
    case 4:
        s->items[0]->vt->f20(s->items[0], 2, 0);
        s->items[1]->vt->fE8(s->items[1], (s32)D_003F4260);
        s->items[1]->vt->f10C(s->items[1], D_00220FE8);
        s->items[1]->vt->f10C(s->items[1], D_003F4260 + 0x50);
        s->items[1]->vt->f10C(s->items[1], D_00220FE8);
        s->items[1]->vt->f10C(s->items[1], D_003F4260 + 0xF0);
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 2, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 2, 0);
        s->items[6]->vt->f20(s->items[6], 2, 0);
        break;
    case 5:
        s->items[0]->vt->f20(s->items[0], 1, 0);
        s->items[1]->vt->fE8(s->items[1], text_get(0x11AF));
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 1, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 1, 0);
        s->items[6]->vt->f20(s->items[6], 1, 0);
        break;
    case 6:
        s->items[0]->vt->f20(s->items[0], 1, 0);
        s->items[1]->vt->fE8(s->items[1], text_get(0x11B0));
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 1, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 1, 0);
        s->items[6]->vt->f20(s->items[6], 1, 0);
        break;
    case 7:
        s->items[0]->vt->f20(s->items[0], 1, 0);
        s->items[1]->vt->fE8(s->items[1], text_get(0x11B0));
        s->items[1]->vt->f10C(s->items[1], D_00220FE8);
        s->items[1]->vt->f10C(s->items[1], D_003CED70);
        s->items[1]->vt->f20(s->items[1], 2, 0);
        gui_element_set_visible(s->f240 | 7, 1);
        gui_element_set_visible(s->f240 | 8, 1);
        gui_element_set_visible(s->f240 | 6, 1);
        gui_element_set_visible(s->f240 | 3, 1);
        gui_element_set_visible(s->f240 | 2, 1);
        gui_element_set_visible(s->f240 | 5, 1);
        gui_element_set_visible(s->f240 | 4, 1);
        s->items[2]->vt->f20(s->items[2], 1, 0);
        s->items[4]->vt->f20(s->items[4], 1, 0);
        s->items[5]->vt->f20(s->items[5], 1, 0);
        s->items[6]->vt->f20(s->items[6], 1, 0);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }

    if (D_002233C8 == 10 || D_002233C8 == 11) {
        func_L00_007647B0(0x18);
        mp_menu_manager->f118 = 14;
    } else if (D_002233C8 == 12) {
        mp_menu_manager->fE0->f2E0 = 1;
        func_L00_007647B0(0x19);
        mp_menu_manager->f118 = 31;
    }
    {
        s32 first = s->items[1]->vt->f90(s->items[1]);
        s32 visible = s->items[1]->vt->f8C(s->items[1]);
        s32 total = s->items[1]->vt->f94(s->items[1]);

        func_L00_00764958(first, visible, total, s->f240 | 7, s->f240 | 8, s->f240 | 6, s->f240 | 5, s->f240 | 3);
    }
    return 1;
}
