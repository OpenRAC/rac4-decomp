#include "common.h"

typedef struct Menu Menu;
typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Menu *, s32);
    u8 pad1C[0x15C - 0x1C];
    void (*f15C)(Menu *, s32);
} MenuMethods;
struct Menu {
    u8 pad0[0xC];
    Menu *fC;
    u8 pad10[0x58 - 0x10];
    MenuMethods *methods;
    u8 pad5C[0xA8 - 0x5C];
    u8 fA8;
    u8 fA9;
};

typedef struct {
    u8 pad0[0x108];
    Menu *popup;
    u8 pad10C[4];
    s32 idle;
    u8 f114;
    u8 pad115[3];
    s32 f118;
} Manager;

typedef struct {
    u8 pad0[0x14];
    s32 event;
} Lobby;

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} NetState;

extern s32 D_0021DDCC;
s32 D_00220D14 = 0;
extern Lobby *D_002233A4;
extern NetState D_00172160;
extern s32 D_00172424[];
extern s32 func_L00_00718768(Manager *, s32);
extern s32 func_0015C818(void);
extern void func_L00_0071A200(Manager *);
extern s32 func_L00_00709E20(s32);
extern void func_L00_00710158(void);
extern void func_L00_00719430(Manager *);
extern void func_00505AD8(s32);
extern s32 func_0015B558(void);
extern void func_0015B548(s32);
extern void func_01E9A858(u8 *, u8 *, s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(Manager *, s32, s32, s32, s32, s32, s32, f32);
extern void func_L00_00708FC0(void);

static inline Menu *open_popup(Manager *self)
{
    Menu *result = 0;
    Menu *menu = self->popup;

    if (menu != 0) {
        if (menu->fA8 != 1) {
            menu = 0;
        }
        result = menu;
    }
    return result;
}

/* Per-frame update of the menu manager: handle input, run the popup and its children,
 * then react to network events, showing a message box after being idle for two seconds. */
void func_L00_00718910(Manager *self)
{
    u8 status[0x40];
    u8 message[0x40];
    s32 input;
    s32 handled = 0;
    s32 event;
    Menu *menu;

    input = func_L00_00718768(self, D_0021DDCC);
    if (open_popup(self) == 0) {
        if (func_0015C818()) {
            func_L00_0071A200(self);
        }
        handled = func_L00_00709E20(input);
        func_L00_00710158();
        func_L00_00719430(self);
    } else {
        func_L00_00709E20(0);
        func_L00_00710158();
    }
    if (self->popup != 0) {
        if (handled == 0) {
            if (self->popup->fA9 == 1) {
                func_00505AD8(4);
            }
            if (self->popup->methods->f18(self->popup, input) == 0) {
                self->popup->methods->f15C(self->popup, input);
            }
            if (self->popup->fA9 == 1) {
                func_00505AD8(0);
            }
        }
        for (menu = self->popup->fC; menu != 0; menu = menu->fC) {
            if (menu->fA9 == 1) {
                func_00505AD8(4);
            }
            menu->methods->f18(menu, 0);
            if (menu->fA9 == 1) {
                func_00505AD8(0);
            }
        }
    }
    if (D_00220D14 != 0) {
        event = D_002233A4->event;
        D_002233A4->event = 0;
        if (event == 0 && D_00172424[0] == 0 && func_0015B558() == 0) {
            self->idle = 0;
            func_L00_00719430(self);
            return;
        } else {
            if (self->f114 == 0) {
                if (D_00172160.f2C4 == 2 || event == 8 || event == 2) {
                    if (++self->idle >= 0x79) {
                        if (open_popup(self) == 0) {
                            self->idle = 0;
                            func_01E9A858(status, message, 0x40);
                            if (func_L00_00719A28(self, func_0045E038(0x2ED6), func_0045E038(0x1189), 0x28, 0, 0, 0, 0.6f) == 0x20) {
                                func_L00_00708FC0();
                                self->f118 = 0xE;
                                return;
                            }
                            D_00172160.f2C4 = 0;
                            func_0015B548(0);
                            self->idle = 0;
                        }
                    }
                    /* The disc keeps these three compares (beqz event; li 0x48, bnel; li 0x38), though both ways go on alike. */
                } else if (event != 0 && event != 0x48 && event != 0x38) {
                    func_L00_00719430(self);
                    return;
                }
            }
        }
        func_L00_00719430(self);
        return;
    }
    /* FAKEMATCH: a dead store. flow1 deletes it, but until then it keeps the jump of the return above, so the last call
     * of func_L00_00719430 is no block end with a (use 0) behind it and jump2 merges the calls of all arms into one. */
    event = 0;
}
