/* Not matching yet: BYTES 794/1160 (261 words differ) (tools/try_func.py func_L00_00710158 --diff). Not part of the build. */
/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} PlayerSlot;

typedef struct {
    u8 pad0[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad0[0x108];
    ConfirmationPanel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} Context;

typedef struct {
    u8 pad0[0x11E];
    u8 f11E;
} Info;

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
    u8 pad38[0x2C];
    Info *f64;
} Session;

typedef s32 (*DialogPredicate)(void);

extern Context *D_00220D14;
extern Session *D_002233A4;
extern PlayerSlot D_003B1738[];
extern s32 D_172160[];
extern s32 D_003F41B8[];
extern u8 D_003F4210[][0xF];
extern char D_00220BE0[];
extern char D_004B7908[];
extern char D_004B7930[];
u8 D_00220B09 __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;

extern void func_L00_0070D230(void);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_01E9E5D0(s32 *, s32);
extern s32 func_L00_0070DCE0(s32);
extern s32 func_L00_0070E490(s32, u8 *);
extern s32 func_L00_007106A8(void);
extern void func_L00_007106C0(void);
extern s32 func_L00_00710700(void);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);
extern s32 func_L00_0070F878(s32);
extern s32 func_001614A8(void);
extern s32 func_0011D920(char *, const char *, ...);

static __inline__ u8 is_host(s32 id) {
    u8 result;

    return result = id != -1 && id == D_003B1738[0].f0;
}

static __inline__ ConfirmationPanel *shown_panel(Context *context) {
    ConfirmationPanel *panel = context->panel;

    if (panel) {
        if (panel->visible != 1) {
            panel = NULL;
        }
        return panel;
    }
    return NULL;
}

static __inline__ ConfirmationPanel *open_panel(Context *context) {
    ConfirmationPanel *panel = context->panel;

    if (panel) {
        if (panel->visible == 1) {
            return panel;
        }
        return NULL;
    }
    return NULL;
}

/* Runs the lobby each frame: the host times out silent players and shows their names, others watch the host's replies. */
void func_L00_00710158(void) {
    char text[0x100];
    Session *session = D_002233A4;
    Context *context = D_00220D14;
    s32 i;

    D_00220B09 = 1;
    if (session->f64->f11E) {
        s32 *owner = session->f34;

        if (~D_003B1738[0].f0) {
            s32 now;

            func_L00_0070D230();
            now = func_0012FEB0(func_0012E370(), 0x24000);
            if (is_host(*D_002233A4->f34)) {
                D_003B1738[0].fC = -1;
                if (D_00220B18 == 1) {
                    func_01E9E5D0(&D_003B1738[0].fC, D_172160[3]);
                }
                D_003F41B8[0] = D_003B1738[0].fC;
                for (i = 1; i < 5; i++) {
                    D_003F41B8[i] = D_003B1738[i].fC;
                    if (D_003B1738[i].f0 != -1) {
                        char *message = D_00220BE0;
                        s32 drop = 0;

                        if (D_003B1738[i].f20 == 0) {
                            if ((now - D_003B1738[i].f24 >= 0x7D1 || D_003B1738[i].f24 == -1) &&
                                func_L00_0070DCE0(D_003B1738[i].f0) == 0 && D_003B1738[i].f28 == 0) {
                                drop = 1;
                                message = D_004B7908;
                            }
                        } else if (D_003B1738[i].f20 == 1) {
                            if (now - D_003B1738[i].f24 >= 0x1F41) {
                                if (!shown_panel(context)) {
                                    if (--D_003B1738[i].f28 == 0) {
                                        drop = 1;
                                        message = D_004B7930;
                                    } else {
                                        D_003B1738[i].f20 = 0;
                                        D_003B1738[i].f24 = -1;
                                    }
                                }
                            }
                        }
                        if (drop) {
                            func_L00_0070E490(D_003B1738[i].f0, (u8 *)message);
                        }
                    }
                }
            } else if (!func_L00_007106A8()) {
                func_L00_007106C0();
            } else if (func_L00_00710700()) {
                if (!shown_panel(context)) {
                    if (!~context->pending_state) {
                        const char *title = func_0045E038(0x2ED6);
                        const char *detail = func_0045E038(0x3411);

                        func_L00_00719A28(context, title, detail, 4, func_L00_00719EE8, 0, 0.6f, 0);
                        func_L00_0070F878(1);
                    }
                }
            }
            {
                s32 id = *owner;

                for (i = 0; i < 5; i++) {
                    if (id == D_003B1738[i].f0) {
                        break;
                    }
                }
            }
            if (i == 5) {
                i = -1;
            }
            if (i != -1) {
                D_003B1738[i].f4 = func_001614A8() != 0;
                D_003B1738[i].f8 = D_172160[5];
            }
        }
    } else {
        s32 j;

        for (j = 4; j >= 0; j--) {
            D_003B1738[j].f24 = -1;
        }
    }
    if (!open_panel(context)) {
        s32 k;

        for (k = 0; k < 5; k++) {
            if (D_003F4210[k][0]) {
                func_0011D920(text, func_0045E038(0x3410), (char *)D_003F4210[k]);
                func_L00_00719A28(context, func_0045E038(0x2ED6), text, 4, func_L00_00719EE8, 0, 0.6f, 0);
                D_003F4210[k][0] = 0;
                break;
            }
        }
    }
    D_00220B09 = 0;
}
