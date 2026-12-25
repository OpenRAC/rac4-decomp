#include "common.h"

typedef struct {
    char pad0[4];
    s32 group[5];
} Row;

typedef struct {
    s32 state;
    u8 locked;
    char pad5[7];
    s32 descId;
    s32 titleId;
    s32 requirement;
    s32 pad18;
    s32 textIds[0x15];
    Row *row;
    char name[4];
} Item;

typedef struct {
    char pad0[0x2C];
    s32 f2C;
} List;

typedef struct {
    char pad0[0x18];
    Row rows[12];
    List list;
    char pad168[0x3C];
} Screen;

extern s32 func_0011D920(s8 *, s8 *, ...);
extern s32 func_0045E038(s32);
extern s32 func_00497848(s32);
extern u32 func_00498918(s32, s32);
extern void func_004A0BE8(void *, s32);
extern void func_004A0BF0(void *, s32, s32);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern void func_004A1440(void *, void *, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_004FC408(void);
extern s32 func_004FD198(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00501730(s32 *, s32, f32);
extern s32 func_00504F68(s32, s64);
extern s32 func_00505238(s32, u32);
extern s32 func_005056C8(s32, s32, s32, s32, s32);
extern s32 func_00505B20(void);
extern s32 func_00505B70(s32, s32);
extern s32 func_00505DD0(s32, s32);
extern void func_004D0A00(void);
extern s32 D_002219A0;
extern u8 D_0021DE30[2];
extern u8 D_0021DE32;
extern u8 D_0021DE33;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s8 D_0021FAF0[];
extern s8 D_0021FAF8[];
extern s8 D_0031A930[];
extern Screen D_0031A960[];
extern Item D_003D95C8[];

/* Builds the twelve-row menu of the player's screen: titles, lock state, prices and the two colour swatches. */
void func_004D0EA8(void) {
    s32 player = func_00505B20();
    Screen *screen = &D_0031A960[player];
    s32 a;
    s32 b;
    s32 widget;
    s32 i;
    s32 same;
    s64 flag;
    s32 cell;
    List *list;
    Row *row;
    s32 *group;
    s8 *title;
    s8 *fmt;
    s32 locked;
    s32 none = -1;

    func_00501638(&D_002219A0, 0x1B, -1);
    func_00505B70(0xF, D_002219A0);
    func_00501730(&D_002219A0, -1, func_00497848(player));
    title = D_0031A930;
    fmt = D_0021FAF0;
    a = func_0045E038(0x234F);
    b = func_0045E038(0x2350);
    func_0011D920(title, fmt, a, b);
    func_00505238(func_004A1A60(&D_002219A0, 0xD), (u32)title);
    widget = func_004A1A60(&D_002219A0, 0xE);
    func_00505238(widget, func_0045E038(0x2355));
    widget = func_004A1A60(&D_002219A0, 0xC);
    func_00505238(widget, func_0045E038(0x2357));
    widget = func_004A1A60(&D_002219A0, 0xB);
    func_00505238(widget, func_0045E038(0x2356));
    if (D_003D95C8[0].locked == 0) {
        widget = func_004A1A60(&D_002219A0, 0xF);
        func_00505238(widget, func_0045E038(D_003D95C8[0].titleId));
    } else {
        widget = func_004A1A60(&D_002219A0, 0xF);
        func_00505238(widget, func_0045E038(0x16F));
    }
    list = &screen->list;
    func_004A1140(list, screen->rows, 0xC, func_004D0A00, 0x1C, 1);
    group = screen->rows[0].group;
    row = screen->rows;

    func_00505DD0(D_002219A0, list->f2C);
    func_004A0BF0(list, func_004A1A60(&D_002219A0, 5), 1);
    func_004A0BE8(list, 1);
    for (i = 0, locked = 1; i < 12; i++, group += 6, row++) {
        Item *item = &D_003D95C8[i];
        func_004A1440(&screen->list, item, -1);
        item->row = row;
        func_0011D920((s8 *)item->name, D_0021FAF8, item->requirement);
        if (func_004FC408() >= item->requirement && item->requirement != none) {
            item->locked = 0;
            widget = func_004A1A60(item->row->group, 3);
            func_00505238(widget, func_0045E038(item->descId));
            widget = func_004A1A60(item->row->group, 2);
            func_00505238(widget, func_0045E038(item->textIds[D_0021DE30[item->state]]));
            if (item->state == 2) {
                s32 r;
                s32 g;
                s32 bl;
                s32 on;

                r = func_00498918(D_0021DE32 - 1, 1);
                g = func_00498918(D_0021DE32 - 1, 0);
                bl = func_00498918(D_0021DE32 - 1, 2);
                func_005056C8(func_004A1A60(item->row->group, 9), r, g, g, bl);
                r = func_00498918(D_0021DE33 - 1, 1);
                g = func_00498918(D_0021DE33 - 1, 0);
                bl = func_00498918(D_0021DE33 - 1, 2);
                func_005056C8(func_004A1A60(item->row->group, 6), r, g, g, bl);
                on = D_0021DE32 == 0;
                if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
                    if (D_0021DE33 != 0) {
                        on = 0;
                    }
                }
                func_00504F68(func_004A1A60(item->row->group, 2), on);
                func_00504F68(func_004A1A60(item->row->group, 7), on ^ 1);
                cell = func_004A1A60(item->row->group, 4);
                flag = 0;
                if (on == 0) {
                    if (D_0021EDD4 == 0) {
                        same = D_0021EDD8 == 1;
                        flag = same;
                    }
                }
                func_00504F68(cell, flag);
            }
        } else if (item->requirement != none) {
            widget = func_004A1A60(item->row->group, 3);
            func_00505238(widget, func_0045E038(0x16F));
            func_00505238(func_004A1A60(item->row->group, 2), (u32)item->name);
            item->locked = locked;
            D_0021DE30[item->state] = 0;
        } else if (func_004FD198() >= 6) {
            widget = func_004A1A60(item->row->group, 3);
            func_00505238(widget, func_0045E038(item->descId));
            widget = func_004A1A60(item->row->group, 2);
            func_00505238(widget, func_0045E038(item->textIds[D_0021DE30[item->state]]));
            item->locked = 0;
        } else {
            widget = func_004A1A60(group, 3);
            func_00505238(widget, func_0045E038(0x16F));
            widget = func_004A1A60(item->row->group, 2);
            func_00505238(widget, func_0045E038(0x328F));
            item->locked = locked;
            D_0021DE30[item->state] = 0;
        }
    }
}
