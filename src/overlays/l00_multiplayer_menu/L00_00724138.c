#include "common.h"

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

extern Session *D_002233A4;
extern View *D_00220D14;
extern Profile D_00172160;
extern s32 D_00220A44;
extern s32 D_00220A48;
extern u8 D_00220A5C;
extern u8 D_00220A5D;
extern u8 D_00220A5E;
extern u8 D_00220A5F;

extern char *func_0045E038(s32);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(char *, char *, ...);
extern void func_L00_0070A7A8(void);
extern void func_L00_0070A808(void);
extern void func_L00_0070A830(void);
extern void func_L00_0070ADF0(void);
extern void func_L00_0070AED0(void);
extern void func_L00_0070B2C0(s32);
extern s32 func_L00_00719A28(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00719C68(void *, char *, char **, s32, s32, s32, s32);
extern s32 func_L00_0071B550(void *, s32);
extern void func_L00_0071BA48(void *, u32);
extern s32 func_L00_00724B90(void *, s32);
extern s32 func_L00_00724DE0(void *);
extern void func_L00_00724E70(void *);
extern void func_L00_00725188(void *);
extern void func_L00_00725350(void *);
extern void func_L00_00725420(void *);
extern void func_L00_00750918(void *, s32, u8);
extern void func_L00_007647B0(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00767A50(void *, s32);
extern s32 func_L00_00768068(void *);
extern s32 func_L00_00768240(void *, s32, char *);
extern s32 func_L00_007692B0(void *, s32);
extern s32 func_L00_0076BE90(s32 *, char *, Answer *);
extern s32 func_L00_00778C58(void *, s32, s32 *);
extern s32 func_L00_0077BB60(u8 *, char *, s32);

/* Whether another clan has challenged this one. */
static __inline__ u8 is_challenged(void) {
    u8 challenged;

    return challenged = D_00220A48 != -1 && D_00220A44 != -1;
}

/* Whether this clan's own challenge is still being sent. */
static __inline__ u8 is_sending(void) {
    u8 sending;

    return sending = D_00220A5D != 0 || D_00220A5E != 0 || D_00220A5F != 0;
}

/* Handles one button on the page of the clan's leader and tells whether it was used. Button 7 acts on the chosen item: a member's details, the clan's city, the clan's tag, two other pages, a challenge, or leaving the clan to another member or for good. Button 8 on a member asks before the member is removed. The buffers for the clan's tag stand in blocks of their own, so that they share their place on the stack. */
s32 func_L00_00724138(Menu *menu, s32 button) {
    View *view = D_00220D14;
    s32 *clan = D_002233A4->clan;
    u8 *words = D_002233A4->words;
    s32 look;

    {
        s32 shown = menu->items[3]->methods->getShown(menu->items[3]);
        s32 first = menu->items[3]->methods->getFirst(menu->items[3]);
        s32 count = menu->items[3]->methods->getCount(menu->items[3]);

        func_L00_00764958(shown, first, count, menu->look | 0x27, menu->look | 0x28, menu->look | 0x26, menu->look | 0x25, menu->look | 0x23);
    }
    if (menu->focus != -1) {
        func_L00_0071BA48(menu, menu->items[menu->focus]->methods->getHint(menu->items[menu->focus]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    func_L00_00725188(menu);
    func_L00_00724E70(menu);
    func_L00_00725350(menu);
    if (func_L00_00724DE0(menu)) {
        return 1;
    }
    look = menu->items[10]->state == 2 ? 2 : 4;
    if (is_challenged()) {
        menu->items[11]->methods->setText(menu->items[11], func_0045E038(0x341B));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    } else if (D_00220A5C != 0 || is_sending()) {
        menu->items[11]->methods->setText(menu->items[11], func_0045E038(0x341C));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    } else {
        menu->items[11]->methods->setText(menu->items[11], func_0045E038(0x341A));
        menu->items[11]->methods->setLook(menu->items[11], look, 0);
    }
    if (func_L00_00724B90(menu, button)) {
        return 1;
    }
    if (func_L00_0071B550(menu, button)) {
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
                func_L00_007647B0(5);
                func_L00_00750918(view->details, menu->member, 1);
                view->page = 29;
            }
            return 1;
        case 10: {
            s32 id = *clan;
            s32 city;

            if (id != -1) {
                func_L00_007647B0(0x38);
                if (func_L00_00778C58(D_002233A4->cities, id, &city)) {
                    view->page = 10;
                }
            }
            return 1;
        }
        case 13: {
            {
                char typed[16];
                char *tag = D_00172160.tag;

                func_0011A9EC(typed, tag);
                func_L00_007647B0(0xA6);
                if (func_L00_00719B80(view, func_0045E038(0x168F), typed, 0, 5, 0, 0, 0, 1) != 2) {
                    func_L00_007647B0(0xA7);
                    if (func_0011AB04(typed) == 0 || func_L00_0077BB60(words, typed, 0)) {
                        Answer answer;

                        if (func_L00_0076BE90(clan, typed, &answer)) {
                            {
                                char label[16];

                                func_0011AFC8(tag, typed, 5);
                                tag[5] = 0;
                                func_0011D920(label, "[%s]", typed);
                                menu->items[9]->methods->setLabel(menu->items[9], label);
                            }
                        } else if (answer.w[6] == -939) {
                            {
                                char message[0x40];

                                func_0011D920(message, func_0045E038(0x3644), typed);
                                func_L00_00719A28(view, "", message, 4, 0, 0, 0, 0.6f);
                            }
                        } else if (answer.w[6] == -938) {
                            D_00172160.tag[0] = 0;
                            menu->items[9]->methods->setLabel(menu->items[9], "");
                            func_L00_0076BE90(clan, 0, 0);
                            if (func_L00_0076BE90(clan, typed, &answer)) {
                                {
                                    char label[16];

                                    func_0011AFC8(tag, typed, 5);
                                    D_00172160.tag[5] = 0;
                                    func_0011D920(label, "[%s]", typed);
                                    menu->items[9]->methods->setLabel(menu->items[9], label);
                                }
                            } else if (answer.w[6] == -939) {
                                char message[0x40];

                                func_0011D920(message, func_0045E038(0x3644), typed);
                                func_L00_00719A28(view, "", message, 4, 0, 0, 0, 0.6f);
                            } else {
                                func_L00_00719A28(view, "", func_0045E038(0x3643), 4, 0, 0, 0, 0.6f);
                            }
                        } else {
                            func_L00_00719A28(view, "", func_0045E038(0x3643), 4, 0, 0, 0, 0.6f);
                        }
                    }
                } else {
                    func_L00_007647B0(0xA8);
                }
            }
            return 1;
        }
        case 14:
            func_L00_007647B0(0x3C);
            view->page = 9;
            return 1;
        case 12:
            func_L00_007647B0(0x3A);
            view->page = 6;
            return 1;
        case 11:
            if (is_challenged()) {
                func_L00_007647B0(0xA5);
                func_L00_0070A7A8();
            } else if (D_00220A5C != 0) {
                func_L00_0070ADF0();
                func_L00_0070A808();
            } else if (is_sending()) {
                func_L00_0070AED0();
                func_L00_0070A830();
            } else {
                func_L00_00725420(menu);
            }
            return 1;
        case 15: {
            s32 choice = 0;

            if (menu->count >= 2) {
                char *rows[2] = { func_0045E038(0xFD2), func_0045E038(0x1706) };

                choice = func_L00_00719C68(view, "", rows, 2, 0, 0, 1);
            }
            if (choice == 0) {
                char *title = func_0045E038(0x1037);

                if (func_L00_00719A28(view, title, func_0045E038(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                    s32 i;

                    for (i = 0; i < menu->count; i++) {
                        if (menu->ids[i] != D_00172160.id) {
                            func_L00_0070B2C0(menu->ids[i]);
                        }
                    }
                    func_L00_00768068(clan);
                    func_L00_00767A50(clan, 0);
                    view->back = 7;
                    D_00172160.tag[0] = 0;
                    return 1;
                }
            } else if (choice == 1) {
                s32 row = func_L00_00719C68(view, func_0045E038(0x1707), &menu->names[1], menu->count - 1, 0, 0, 1);

                if (row >= 0) {
                    func_L00_00768240(clan, menu->ids[row + 1], menu->names[row]);
                    func_L00_00767A50(clan, 0);
                    view->back = 5;
                    return 1;
                }
            }
            break;
        }
        }
    }
    if (button >= 1 && button <= 4) {
        func_L00_007647B0(5);
        menu->moved = 1;
    }
    if (button == 8 && menu->focus == 3 && menu->member >= 0 && menu->member != *D_002233A4->self) {
        u8 question[0x80];
        u8 joined[0x50];
        s32 answer;

        func_0011D920((char *)question, func_0045E038(0x1038), "");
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
        answer = func_L00_00719A28(view, (char *)question, func_0045E038(0x1031), 3, 0, 0, 0, 0.6f);
        if (answer == 1) {
            func_L00_007692B0(D_002233A4->clan, menu->member);
            menu->stale = answer;
        }
        return 1;
    }
    if (menu->focus != -1) {
        func_L00_0071BA48(menu, menu->items[menu->focus]->methods->getHint(menu->items[menu->focus]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return 0;
}
